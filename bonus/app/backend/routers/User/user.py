from fastapi import APIRouter
from routers.User.util import subscribe, utils
from schemas import Body

# All routes in this file will now start with /user
router = APIRouter(
    prefix="/user",
    tags=["user"]
)

router.include_router(subscribe.router)
router.include_router(utils.router)

@router.get("/")
async def users():
    return {"user": "CurrentUserName"}

@router.get("/{user_id}")
async def user(user_id: str):
    return {"user": user_id}


# --------- user connection routes -----------------

# login the user based on a user_name
@router.get("/login/{user_name}")
async def login(user_name: str):
    return {"login": user_name}

# logout the user through a post with the user_id in the body.
@router.post("/logout")
async def logout(body: Body):
    return {"logout": body.user_id}
