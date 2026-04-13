import asyncio

#define MSG_RECEIVED "EVT|MSG_RECEIVED|"
#define BAD_REQUEST "400|BAD_REQUEST"
#define UNAUTHORIZED "401|UNAUTHORIZED";
#define UNKNOWN_TEAM "404|UNKNOWN_TEAM|"
#define UNKNOWN_USER "404|UNKNOWN_USER|"
#define UNKNOWN_CHANNEL "404|UNKNOWN_CHANNEL|"
#define UNKNOWN_THREAD "404|UNKNOWN_THREAD|"
#define ALREADY_EXISTS "409|ALREADY_EXISTS"
#define INTERNAL_ERROR "500|INTERNAL_ERROR"
#define OK "200|OK"
#define END "200|END"

def parse_line(line: str):
    # .strip() handles both \n and that \r we see in your log
    line = line.strip()
    if not line: return None
    
    parts = line.split('|')
    
    # 1. Handle Events (Proactive push from server)
    if parts[0] == "EVT" and len(parts) >= 2:
        return {
            "type": "event",
            "event_type": parts[1],
            "data": parts[2:]
        }
        
    # 2. Handle Responses (Reactive from commands)
    if parts[0].isdigit():
        code_val = parts[0]
        action = parts[1] if len(parts) > 1 else ""
        
        # Generic structure for all codes (200, 400, 404, etc.)
        return {
            "type": "response",
            "code": code_val,
            "message": action, # This will now be "LOGIN", "USER", "OK", etc.
            "data": parts[2:]
        }
            
    return {"type": "unknown", "raw": line}