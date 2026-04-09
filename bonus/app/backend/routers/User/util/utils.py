from fastapi import APIRouter
from schemas import Body

# All routes in this file will now start with /user
router = APIRouter(
    prefix="/utils",
    tags=["utils"]
)

# uses a given thread using the nested IDs and the user_id.
@router.post("/use/{team_id}/{channel_id}/{thread_id}")
async def use(body: Body, team_id: str, channel_id: str, thread_id: str):
    return {"team": team_id}

# based on the context, list all the sub resources
@router.post("/list")
async def list(body: Body):
    return {"list" : body.user_id}

# based on the context, display details of the current resource
@router.post("/info")
async def info(body: Body):
    return {"info" : body.user_id}

@router.post("/create/{team_id}")
async def create(body: Body, team_id: str):
    return {"team": team_id}