# MyTeams Protocol — RFC
**Authors:** Teamzer  
---

## Table of Contents

1. Introduction
2. Transport Layer
3. Message Format
4. Framing & Buffering
5. OpCodes — Client → Server
6. OpCodes — Server → Client (Responses)
7. OpCodes — Server → Client (Events)
8. Status Codes
9. Complete Exchange Examples
10. Length Constraints
11. Error Handling
12. State Machine (Context)

---

## 1. Introduction

MyTeams Protocol (MTP) is a text-based, line-oriented application protocol
for a collaborative communication platform. It operates over TCP and is
inspired by IRC and SMTP in its design philosophy: human-readable,
debuggable with standard tools (netcat, telnet), and easy to implement in C/C++.

All communication is client-initiated (request/response), except for
server-push events (EVT) which are broadcast asynchronously to subscribed
clients.

---

## 2. Transport Layer

- Protocol: TCP (IPv4)
- Default port: defined at launch via CLI argument
- Encoding: UTF-8 (ASCII subset recommended for UUIDs and names)
- Connection: persistent (one TCP connection per client session)

---

## 3. Message Format

Every message — in both directions — follows this format:

```
FIELD_0|FIELD_1|FIELD_2|...|FIELD_N\r\n
```

Rules:
- Fields are separated by the pipe character `|` (0x7C)
- Every message ends with CRLF `\r\n` (0x0D 0x0A)
- `FIELD_0` is always the OpCode (a string constant, see §5/6/7)
- **The last field is a "rest field"**: it extends until `\r\n` and MAY
  contain `|` characters. This is used for message bodies, descriptions,
  and thread content that may contain arbitrary text.
- All other fields (non-last) MUST NOT contain `|` or `\r\n`
- UUIDs follow RFC 4122 format: `xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx`

Example:
```
SEND|550e8400-e29b-41d4-a716-446655440000|hello | world, how are you?\r\n
```
Here `hello | world, how are you?` is the rest field — the `|` inside it
is part of the message body, not a separator.

---

## 4. Framing & Buffering

TCP is a stream protocol. Implementations MUST buffer incoming data and
extract complete messages delimited by `\r\n`. A single `recv()` call may
contain zero, one, or multiple complete messages, or a partial message.

Recommended approach (C++):

```
feed(bytes) → append to internal string buffer
flush()     → while \r\n found: extract and parse line, remove from buffer
```

Implementations MUST handle:
- Partial messages across multiple recv() calls
- Multiple messages in a single recv() call
- Empty lines (MUST be silently ignored)

---

## 5. OpCodes — Client → Server

### 5.1 Authentication

#### LOGIN
Set the username for this connection. If the username does not exist on
the server, a new user is created. If it exists, the user is reconnected.

```
LOGIN|<user_name>\r\n
```

| Field     | Type   | Constraints          |
|-----------|--------|----------------------|
| user_name | string | MAX_NAME_LENGTH (32) |

---

#### LOGOUT
Disconnect from the server. The server marks the user as offline.

```
LOGOUT\r\n
```

No fields. The server closes the TCP connection after sending the response.

---

### 5.2 User Operations

#### USERS
Request the full list of users registered on the server.
Requires: logged in.

```
USERS\r\n
```

---

#### USER
Request details about a specific user.
Requires: logged in.

```
USER|<user_uuid>\r\n
```

---

#### SEND
Send a private message to another user.
Requires: logged in.

```
SEND|<receiver_uuid>|<message_body>\r\n
```

| Field          | Type   | Constraints           |
|----------------|--------|-----------------------|
| receiver_uuid  | UUID   | must exist            |
| message_body   | string | MAX_BODY_LENGTH (512) |

---

#### MESSAGES
List all private messages exchanged with a specific user.
Requires: logged in.

```
MESSAGES|<user_uuid>\r\n
```

---

### 5.3 Team Operations

#### SUBSCRIBE
Subscribe to a team. The client will receive all events from this team.
Requires: logged in.

```
SUBSCRIBE|<team_uuid>\r\n
```

---

#### UNSUBSCRIBE
Unsubscribe from a team.
Requires: logged in.

```
UNSUBSCRIBE|<team_uuid>\r\n
```

---

#### SUBSCRIBED
List all teams the current user is subscribed to (no argument),
or list all users subscribed to a specific team.
Requires: logged in.

```
SUBSCRIBED\r\n
SUBSCRIBED|<team_uuid>\r\n
```

---

### 5.4 Context (USE)

#### USE
Set the command context. Determines what CREATE / LIST / INFO operate on.

```
USE\r\n
USE|<team_uuid>\r\n
USE|<team_uuid>|<channel_uuid>\r\n
USE|<team_uuid>|<channel_uuid>|<thread_uuid>\r\n
```

| Context level | Fields set                           |
|---------------|--------------------------------------|
| NONE          | (no arguments)                       |
| TEAM          | team_uuid                            |
| CHANNEL       | team_uuid + channel_uuid             |
| THREAD        | team_uuid + channel_uuid + thread_uuid |

The context is stored server-side per client connection.

---

### 5.5 Context-Dependent Operations

#### CREATE
Create a sub-resource based on current context.

| Context | Effect                            | Arguments                    |
|---------|-----------------------------------|------------------------------|
| NONE    | Create a team                     | `name\|description`          |
| TEAM    | Create a channel in current team  | `name\|description`          |
| CHANNEL | Create a thread in current channel| `title\|body`                |
| THREAD  | Create a reply in current thread  | `body`                       |

```
CREATE|<name_or_title>|<description_or_body>\r\n   (NONE/TEAM/CHANNEL)
CREATE|<body>\r\n                                   (THREAD — rest field)
```

---

#### LIST
List sub-resources based on current context.

| Context | Effect                            |
|---------|-----------------------------------|
| NONE    | List all teams                    |
| TEAM    | List channels in current team     |
| CHANNEL | List threads in current channel   |
| THREAD  | List replies in current thread    |

```
LIST\r\n
```

---

#### INFO
Display details of the current resource based on context.

| Context | Effect                            |
|---------|-----------------------------------|
| NONE    | Info about logged-in user         |
| TEAM    | Info about current team           |
| CHANNEL | Info about current channel        |
| THREAD  | Info about current thread         |

```
INFO\r\n
```

---

## 6. OpCodes — Server → Client (Responses)

All responses begin with a 3-digit status code (see §8).

### 6.1 Authentication

```
200|LOGIN|<user_uuid>|<user_name>\r\n
```

---

### 6.2 User Responses

One line per user in list responses. The list ends with `200|END\r\n`.

```
200|USER|<user_uuid>|<user_name>|<is_online>\r\n
200|END\r\n
```

`is_online`: `1` = connected, `0` = offline.

---

### 6.3 Private Messages

One line per message. List ends with `200|END\r\n`.

```
200|MSG|<sender_uuid>|<timestamp>|<message_body>\r\n
200|END\r\n
```

`timestamp`: Unix timestamp (integer, seconds since epoch).

---

### 6.4 Teams

```
200|TEAM|<team_uuid>|<team_name>|<team_description>\r\n
200|END\r\n
```

For CREATE team (confirmation):
```
200|TEAM_CREATED|<team_uuid>|<team_name>|<team_description>\r\n
```

---

### 6.5 Subscriptions

```
200|SUBSCRIBED|<user_uuid>|<team_uuid>\r\n
200|UNSUBSCRIBED|<user_uuid>|<team_uuid>\r\n
```

---

### 6.6 Channels

```
200|CHANNEL|<channel_uuid>|<channel_name>|<channel_description>\r\n
200|END\r\n
```

For CREATE channel:
```
200|CHANNEL_CREATED|<channel_uuid>|<channel_name>|<channel_description>\r\n
```

---

### 6.7 Threads

```
200|THREAD|<thread_uuid>|<user_uuid>|<timestamp>|<title>|<body>\r\n
200|END\r\n
```

For CREATE thread:
```
200|THREAD_CREATED|<thread_uuid>|<user_uuid>|<timestamp>|<title>|<body>\r\n
```

---

### 6.8 Replies

```
200|REPLY|<thread_uuid>|<user_uuid>|<timestamp>|<body>\r\n
200|END\r\n
```

For CREATE reply:
```
200|REPLY_CREATED|<thread_uuid>|<user_uuid>|<timestamp>|<body>\r\n
```

---

### 6.9 Simple Acks

```
200|OK\r\n
```

Used when a successful operation produces no data to return.

---

## 7. OpCodes — Server → Client (Events)

Events are prefixed with `EVT` and sent asynchronously to all relevant
clients without them having requested it.

### Rules for event delivery:
- `EVT_USER_LOGGED_IN` / `EVT_USER_LOGGED_OUT`: sent to all logged-in users
- `EVT_TEAM_CREATED`: sent to all logged-in users
- `EVT_CHANNEL_CREATED`: sent to all users subscribed to the team
- `EVT_THREAD_CREATED`: sent to all users subscribed to the team
- `EVT_REPLY_CREATED`: sent to all users subscribed to the team
- `EVT_MSG_RECEIVED`: sent only to the receiver

```
EVT|USER_LOGGED_IN|<user_uuid>|<user_name>\r\n
EVT|USER_LOGGED_OUT|<user_uuid>|<user_name>\r\n
EVT|TEAM_CREATED|<team_uuid>|<team_name>|<team_description>\r\n
EVT|CHANNEL_CREATED|<channel_uuid>|<channel_name>|<channel_description>\r\n
EVT|THREAD_CREATED|<thread_uuid>|<user_uuid>|<timestamp>|<title>|<body>\r\n
EVT|REPLY_CREATED|<thread_uuid>|<user_uuid>|<timestamp>|<body>\r\n
EVT|MSG_RECEIVED|<sender_uuid>|<message_body>\r\n
```

Note: The creator of a resource also receives the corresponding EVT.
The `200|*_CREATED` response is sent first, then the EVT is broadcast.

---

## 8. Status Codes

| Code | Meaning           | Description                                     |
|------|-------------------|-------------------------------------------------|
| 200  | OK                | Request succeeded                               |
| 401  | UNAUTHORIZED      | Action requires login or subscription           |
| 404  | UNKNOWN_TEAM      | team_uuid does not exist                        |
| 404  | UNKNOWN_CHANNEL   | channel_uuid does not exist                     |
| 404  | UNKNOWN_THREAD    | thread_uuid does not exist                      |
| 404  | UNKNOWN_USER      | user_uuid does not exist                        |
| 409  | ALREADY_EXISTS    | Resource with this name already exists          |
| 400  | BAD_REQUEST       | Malformed message (wrong field count, etc.)     |

Error format:
```
401|UNAUTHORIZED\r\n
404|UNKNOWN_TEAM|<team_uuid>\r\n
404|UNKNOWN_USER|<user_uuid>\r\n
409|ALREADY_EXISTS\r\n
400|BAD_REQUEST\r\n
```

---

## 9. Complete Exchange Examples

### 9.1 Login — new user

```
C→S  LOGIN|alice\r\n
S→C  200|LOGIN|a1b2c3d4-...|alice\r\n
S→C  EVT|USER_LOGGED_IN|a1b2c3d4-...|alice\r\n   (broadcast to all)
```

### 9.2 Login — existing user

```
C→S  LOGIN|alice\r\n
S→C  200|LOGIN|a1b2c3d4-...|alice\r\n
S→C  EVT|USER_LOGGED_IN|a1b2c3d4-...|alice\r\n
```

### 9.3 List users

```
C→S  USERS\r\n
S→C  200|USER|uuid1|alice|1\r\n
S→C  200|USER|uuid2|bob|0\r\n
S→C  200|USER|uuid3|carol|1\r\n
S→C  200|END\r\n
```

### 9.4 Send private message

```
C→S  SEND|uuid2|hey bob, tu veux /jouer | ou pas ?\r\n
S→C  200|OK\r\n
     (bob's client receives:)
S→C  EVT|MSG_RECEIVED|uuid1|hey bob, tu veux /jouer | ou pas ?\r\n
```

### 9.5 Create a team

```
C→S  USE\r\n
S→C  200|OK\r\n
C→S  CREATE|Engineering|Team for backend devs\r\n
S→C  200|TEAM_CREATED|team-uuid|Engineering|Team for backend devs\r\n
     (all logged-in clients receive:)
S→C  EVT|TEAM_CREATED|team-uuid|Engineering|Team for backend devs\r\n
```

### 9.6 Subscribe and create channel + thread

```
C→S  SUBSCRIBE|team-uuid\r\n
S→C  200|SUBSCRIBED|user-uuid|team-uuid\r\n

C→S  USE|team-uuid\r\n
S→C  200|OK\r\n

C→S  CREATE|general|General discussion\r\n
S→C  200|CHANNEL_CREATED|chan-uuid|general|General discussion\r\n
     (subscribers receive EVT|CHANNEL_CREATED|...)

C→S  USE|team-uuid|chan-uuid\r\n
S→C  200|OK\r\n

C→S  CREATE|First post|Hello everyone, this is the first thread\r\n
S→C  200|THREAD_CREATED|thread-uuid|user-uuid|1711234567|First post|Hello everyone, this is the first thread\r\n
     (subscribers receive EVT|THREAD_CREATED|...)
```

### 9.7 List replies in a thread

```
C→S  USE|team-uuid|chan-uuid|thread-uuid\r\n
S→C  200|OK\r\n

C→S  LIST\r\n
S→C  200|REPLY|thread-uuid|user-uuid1|1711234600|great post!\r\n
S→C  200|REPLY|thread-uuid|user-uuid2|1711234700|agreed\r\n
S→C  200|END\r\n
```

### 9.8 Unauthorized action

```
C→S  USERS\r\n        (without being logged in)
S→C  401|UNAUTHORIZED\r\n
```

### 9.9 Unknown team

```
C→S  SUBSCRIBE|bad-uuid\r\n
S→C  404|UNKNOWN_TEAM|bad-uuid\r\n
```

### 9.10 Logout

```
C→S  LOGOUT\r\n
S→C  200|OK\r\n
     (all logged-in clients receive:)
S→C  EVT|USER_LOGGED_OUT|user-uuid|alice\r\n
     [server closes TCP connection]
```

---

## 10. Length Constraints

Defined in `shared/Protocol.hpp`:

| Constant              | Value | Applies to                          |
|-----------------------|-------|-------------------------------------|
| MAX_NAME_LENGTH       | 32    | user names, team/channel names      |
| MAX_DESCRIPTION_LENGTH| 255   | team and channel descriptions       |
| MAX_BODY_LENGTH       | 512   | message bodies, thread bodies, replies |
| UUID_LENGTH           | 36    | RFC 4122 UUID string representation |

The server MUST reject (400|BAD_REQUEST) any message where a field
exceeds its maximum length.

---

## 11. Error Handling

### 11.1 Unknown OpCode

If the server receives an unrecognized OpCode, it responds with:
```
400|BAD_REQUEST\r\n
```
The connection is NOT terminated.

### 11.2 Missing fields

If a message has fewer fields than required by its OpCode:
```
400|BAD_REQUEST\r\n
```

### 11.3 Connection loss

When a client disconnects without sending LOGOUT, the server:
1. Marks the user as offline
2. Broadcasts `EVT|USER_LOGGED_OUT|<uuid>|<name>\r\n` to all logged-in clients
3. Removes the client's context and fd from the poll set

### 11.4 Server shutdown (SIGINT)

The server:
1. Saves all data to disk
2. Sends `EVT|USER_LOGGED_OUT` for all connected users (optional)
3. Closes all TCP connections
4. Exits cleanly

---

## 12. State Machine (Context)

The USE command transitions the client's context on the server side.
Each client has an independent context.

```
          USE (no args)
    ┌─────────────────────────────────────┐
    │                                     ▼
    │   USE|team         USE (no args)  [NONE]
    │  ──────────►  [TEAM]  ◄──────────
    │                 │
    │   USE|team|chan  │  USE|team
    │  ──────────►  [CHANNEL]  ◄───────
    │                 │
    │   USE|team|chan  │  USE|team|chan
    │        |thread  │
    │  ──────────►  [THREAD]  ◄────────
    └─────────────────────────────────────┘
```

| Context | CREATE effect    | LIST effect      | INFO effect      |
|---------|-----------------|-----------------|-----------------|
| NONE    | Create team      | List all teams   | Current user     |
| TEAM    | Create channel   | List channels    | Current team     |
| CHANNEL | Create thread    | List threads     | Current channel  |
| THREAD  | Create reply     | List replies     | Current thread   |

Context is reset to NONE when the client logs out or disconnects.

---

*End of RFC — MyTeams Protocol*
