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
    loop = asyncio.get_event_loop()
    
    try:
        cpp_sock.connect(("server", 6767))
        cpp_sock.setblocking(False)
        
        # 1. Login
        await loop.sock_sendall(cpp_sock, f"login|{username}\n".encode())

        async def listen_to_cpp():
            buffer = ""
            try:
                while True:
                    data = await loop.sock_recv(cpp_sock, 4096)
                    if not data: 
                        print("C++ disconnected (EOF)")
                        break
                    buffer += data.decode()
                    while "\n" in buffer:
                        line, buffer = buffer.split("\n", 1)
                        if line.strip():
                            await websocket.send_json(parse_line(line))
            except Exception as e:
                print(f"TCP Error: {e}")

        async def listen_to_web():
            try:
                while True:
                    user_command = await websocket.receive_text()
                    # Clean command and ensure newline
                    clean_cmd = user_command.lstrip('/').strip()
                    await loop.sock_sendall(cpp_sock, f"{clean_cmd}\n".encode())
            except WebSocketDisconnect:
                pass # Handled in finally
            except Exception as e:
                print(f"Web Error: {e}")

        task1 = asyncio.create_task(listen_to_cpp())
        task2 = asyncio.create_task(listen_to_web())

        await asyncio.wait([task1, task2], return_when=asyncio.FIRST_COMPLETED)

    except Exception as e:
        print(f"Bridge Setup Failure: {e}")
    finally:
        # 2. FORCE LOGOUT ON CLOSE
        try:
            await loop.sock_sendall(cpp_sock, b"logout\n")
            await asyncio.sleep(0.1) 
        except:
            pass
            
        cpp_sock.close()
        try:
            await websocket.close()
        except:
            pass
        print(f"Cleanly logged out {username}")