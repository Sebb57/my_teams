from fastapi import APIRouter

router = APIRouter(
    prefix="/teams",
    tags=["teams"]
)

# this route lists all teams in the server, for joining later.
@router.get("/")
async def teams():
    return [{"teams1": {"users" : ["user1", "user2", "user3"],
                    "channels" : [
                        {"name" : "channel1",
                            "id" : "1266253762"},
                        {"name" : "channel2",
                            "id" : "0226203962"}
                        ],
                    "open" : False}},
        {"teams2": {"users" : ["user5", "user2", "user1"],
                    "channels" : [
                        {"name" : "channel1",
                            "id" : "1266253762"},
                        {"name" : "channel2",
                            "id" : "0226203962"}
                                    ],
                    "open" : True}}]

