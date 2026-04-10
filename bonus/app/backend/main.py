from fastapi import FastAPI, HTTPException, WebSocket
import socket
import asyncio
from send_tcp import parse_line

app = FastAPI()

@app.get("/")
def read_root():
    return {"myTeams": "FastAPI Backend"}

@app.websocket("/ws/{username}")
async def websocket_endpoint(websocket: WebSocket, username: str):
    await websocket.accept()
    
    # Use a try block to ensure we always close the TCP socket if things fail
    cpp_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    try:
        cpp_sock.connect(("server", 6767))
        cpp_sock.setblocking(False)
        loop = asyncio.get_event_loop()

        # Login immediately
        await loop.sock_sendall(cpp_sock, f"login|{username}\n".encode())

        async def listen_to_cpp():
            buffer = ""
            while True:
                # recv returns empty bytes if the C++ server closes the connection
                data = await loop.sock_recv(cpp_sock, 4096)
                if not data:
                    print("C++ Server disconnected.")
                    break
                
                buffer += data.decode()
                while "\n" in buffer:
                    line, buffer = buffer.split("\n", 1)
                    if line.strip():
                        parsed = parse_line(line)
                        await websocket.send_json(parsed)

        async def listen_to_web():
            while True:
                # This will raise an exception if the browser closes the tab
                user_command = await websocket.receive_text()
                await loop.sock_sendall(cpp_sock, f"{user_command}\n".encode())

        # If either the web or the cpp connection dies, stop everything.
        done, pending = await asyncio.wait(
            [asyncio.create_task(listen_to_cpp()), 
             asyncio.create_task(listen_to_web())],
            return_when=asyncio.FIRST_COMPLETED
        )
        
        # Clean up remaining task
        for task in pending:
            task.cancel()

    except Exception as e:
        print(f"Bridge Error: {e}")
    finally:
        cpp_sock.close()
        print(f"Connection for {username} cleaned up.")