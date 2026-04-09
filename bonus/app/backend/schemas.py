# app/schemas.py
from pydantic import BaseModel

# The body used to make requests throughout the app.
class Body(BaseModel):
    user_name: str
    user_id: str
