from fastapi import APIRouter
from schemas import Body

# All routes in this file will now start with /user
router = APIRouter(
    prefix="/discussion",
    tags=["discussion"]
)

# sends a message to the given userID along with a message.
@router.post("/{user_id}/{message_body}")
async def send(body: Body, user_id: str, message_body: str):
    return {"user": message_body}

# sends a message to the given userID along with a message.
@router.post("/{user_id}")
async def messages(body: Body, user_id: str):
    return {"user": user_id}

