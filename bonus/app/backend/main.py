from fastapi import FastAPI, HTTPException
from routers import discussion
from routers.User import user
from routers.Teams import teams
from send_tcp import send_tcp_message

app = FastAPI()

app.include_router(user.router)
app.include_router(teams.router)
app.include_router(discussion.router)

@app.get("/")
def read_root():
    return {"myTeams": "FastAPI Backend"}

@app.get("/status")
async def get_server_status():
    try:
        raw_response = await send_tcp_message("help")
        return {
            "status": "success",
            "cpp_response": raw_response
        }
    except Exception as e:
        # This will tell us if the C++ server is the problem or the Python code
        raise HTTPException(status_code=500, detail=f"Bridge Error: {str(e)}")