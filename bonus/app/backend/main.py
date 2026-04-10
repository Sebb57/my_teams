from fastapi import FastAPI, WebSocketDisconnect, WebSocket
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
    cpp_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    
    try:
        cpp_sock.connect(("server", 6767))
        cpp_sock.setblocking(False)
        loop = asyncio.get_event_loop()
        await loop.sock_sendall(cpp_sock, f"login|{username}\n".encode())

        async def listen_to_cpp():
            try:
                buffer = ""
                while True:
                    data = await loop.sock_recv(cpp_sock, 4096)
                    if not data: break
                    buffer += data.decode()
                    while "\n" in buffer:
                        line, buffer = buffer.split("\n", 1)
                        if line.strip():
                            await websocket.send_json(parse_line(line))
            except Exception as e:
                print(f"TCP side error: {e}")

        async def listen_to_web():
            try:
                while True:
                    user_command = await websocket.receive_text()
                    # Strip the / here as well if you want extra safety
                    clean_cmd = user_command.lstrip('/')
                    await loop.sock_sendall(cpp_sock, f"{clean_cmd}\n".encode())
            except WebSocketDisconnect:
                print(f"User {username} disconnected (Browser closed/refreshed)")
            except Exception as e:
                print(f"Web side error: {e}")

        # Use create_task so we can manage them
        task1 = asyncio.create_task(listen_to_cpp())
        task2 = asyncio.create_task(listen_to_web())

        # Wait until one dies
        await asyncio.wait([task1, task2], return_when=asyncio.FIRST_COMPLETED)

    except Exception as e:
        print(f"Connection setup failed: {e}")
    finally:
        # Crucial: Clean up everything
        cpp_sock.close()
        if not websocket.client_state.name == "DISCONNECTED":
            await websocket.close()
        print(f"Bridge closed for {username}")