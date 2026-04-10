import asyncio

async def send_tcp_message(message: str, host: str = "127.0.0.1", port: int = 8080):
    reader, writer = await asyncio.open_connection(host, port)

    writer.write(f"{message}\n".encode())
    await writer.drain()

    data = await reader.read(1024)
    
    writer.close()
    await writer.wait_closed()
    return data.decode().strip()