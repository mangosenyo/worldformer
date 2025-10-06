
import asyncio
import websockets


class Ingest:
     #static method

    async def connect_and_send():
        uri = "ws://localhost:8765"
        async with websockets.connect(uri) as websocket:
            await websocket.send("Hello, server!")
            response = await websocket.recv()
            print(f"Received from server: {response}")

    if __name__ == "__main__":
        asyncio.run(connect_and_send())
