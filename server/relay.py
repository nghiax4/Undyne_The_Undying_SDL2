"""Multiplayer relay: pairs players into rooms of two and forwards each
player's messages to their partner.

Protocol (plain text):
    Before a player is in a room:
        "create"       -> "room <CODE>"
        "join <CODE>"  -> "start" to both players once two are in,
                          or "no such room" / "room full"
        anything else  -> "unknown message"
    Waiting alone in a room:
        the player leaves -> the relay keeps the room for a while, because
                          phones drop the connection when switching apps.
                          They can come back with "join <CODE>"
    With a partner in the room:
        any message    -> forwarded to the partner
        a player leaves -> the partner gets "partner left", and the
                          relay closes the partner's connection too
"""

import asyncio
import logging
import random
import string

from websockets.asyncio.server import ServerConnection, serve
from websockets.exceptions import ConnectionClosed, ConnectionClosedError

HOST = "localhost"
PORT = 8765
CODE_LENGTH = 4
ROOM_SIZE = 2
KEEP_EMPTY_ROOM_SECONDS = 120

log = logging.getLogger("relay")

# Room code -> the connections in that room.
rooms: dict[str, list[ServerConnection]] = {}

# Room code -> the timer that will delete that room. Only empty rooms have one.
delete_timers: dict[str, asyncio.TimerHandle] = {}


def new_code() -> str:
    while True:
        code = "".join(random.choices(string.ascii_uppercase, k=CODE_LENGTH))
        if code not in rooms:
            return code


async def send_quietly(websocket: ServerConnection, message: str) -> None:
    """Send a message, skipping a connection that has already closed.

    That connection's own handler is about to clean up after it, so there's
    nothing to do here, and the sender shouldn't be disconnected because of it.
    """
    try:
        await websocket.send(message)
    except ConnectionClosed:
        pass


async def enter_room(websocket: ServerConnection, message: str) -> str | None:
    """Handle a message from a player who isn't in a room yet.

    Returns the room's code if the player is now in a room, otherwise None.
    """
    match message.split():
        case ["create"]:
            code = new_code()
            rooms[code] = [websocket]
            log.info("room %s created", code)
            await websocket.send(f"room {code}")
            return code
        case ["join", code]:
            room = rooms.get(code)
            if room is None:
                await websocket.send("no such room")
            elif len(room) >= ROOM_SIZE:
                await websocket.send("room full")
            else:
                # Someone is in the room again, so don't delete it
                if code in delete_timers:
                    delete_timers.pop(code).cancel()
                room.append(websocket)
                log.info("room %s joined", code)
                if len(room) == ROOM_SIZE:
                    log.info("room %s started", code)
                    for player in room:
                        await send_quietly(player, "start")
                return code
        case _:
            await websocket.send("unknown message")
    return None


def delete_empty_room(code: str) -> None:
    # Joining cancels the timer that runs this, so nobody can be in the room
    assert len(rooms[code]) == 0
    del rooms[code]
    del delete_timers[code]
    log.info("room %s deleted, nobody came back", code)


async def leave_room(websocket: ServerConnection, code: str) -> None:
    """Take a player out of their room.

    If they were waiting alone, the room is kept for a while so they can come
    back. If the match had started, the room ends, and their partner is told
    and disconnected.

    When a match ends, both players run this, in either order. Whoever runs it
    first takes the room out of `rooms`; the second finds it gone already.
    """
    room = rooms.get(code)
    if room is None:
        return

    if len(room) < ROOM_SIZE:
        room.remove(websocket)
        log.info("room %s is empty", code)
        # call_later runs the function after that many seconds, without waiting here
        delete_timers[code] = asyncio.get_running_loop().call_later(
            KEEP_EMPTY_ROOM_SECONDS, delete_empty_room, code
        )
        return

    del rooms[code]
    log.info("room %s ended", code)
    for player in room:
        if player is not websocket:
            await send_quietly(player, "partner left")
            await player.close()


async def handler(websocket: ServerConnection) -> None:
    code: str | None = None
    try:
        async for message in websocket:
            if code is None:
                code = await enter_room(websocket, message)
            else:
                for player in rooms.get(code, []):
                    if player is not websocket:
                        await send_quietly(player, message)
    except ConnectionClosedError:
        # The connection dropped without a goodbye, e.g. a phone lost signal.
        log.info("connection dropped")
    finally:
        if code is not None:
            await leave_room(websocket, code)


async def main() -> None:
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(message)s")
    async with serve(handler, HOST, PORT) as server:
        await server.serve_forever()


if __name__ == "__main__":
    asyncio.run(main())
