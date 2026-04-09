from fastapi import APIRouter
from schemas import Body

# All routes in this file will now start with /user
router = APIRouter(
    prefix="/subscribe",
    tags=["subscribe"]
)

# subscribe the user to a given team using the team_id and the user id.
@router.post("/{team_id}")
async def subscribe(body: Body, team_id: str):
    return {"team": team_id}

# Check if a user is subscribed using team id and the user id in the body.
@router.post("/{team_id}")
async def subscribed(body: Body, team_id: str):
    return {"team": team_id}

# unsubscribe to a team using its id, and the user_id passed inside the body.
@router.post("/{team_id}")
async def unsubscribe(body: Body, team_id: str):
    return {"team": team_id}


