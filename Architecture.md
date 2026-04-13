# MyTeams Basic Architecture and Protocol (RFC-style)

## 1. Scope

This implementation provides a minimal, coherent baseline architecture for:
- multiple concurrent clients on one TCP server (poll-based),
- login/user listing,
- user-to-user private messaging,
- a basic interactive CLI client.

It intentionally limits features to a small subset while keeping extension points clean.

## 2. High-Level Architecture

### 2.1 Server

- **Single-process, single-thread event loop** using `poll(2)`.
- One listening socket and one control socket per connected client.
- In-memory state:
  - users (`uuid`, `name`, connection count),
  - active sessions (`fd`, read buffer, logged-in user),
  - private messages (`sender_uuid`, `receiver_uuid`, `body`, `timestamp`).
- Logging integration with `libs/myteams/logging_server.h` for user/message events.

### 2.2 Client (CLI)

- Single TCP control connection.
- `poll(2)` over:
  - `stdin` for command input,
  - socket for responses + async events.
- Uses `libs/myteams/logging_client.h` for required display/events.

## 3. Concurrency Model

- No threads and no fork.
- Server iterates all ready file descriptors each poll cycle.
- Partial reads are buffered per client until newline-delimited frames are complete.
- This avoids blocking one client while handling another.

## 4. Protocol

### 4.1 Transport and framing

- TCP, UTF-8 text, newline (`\n`) delimited frames.
- Each frame is one protocol line.
- Quoted fields use `"` with escaping of `\"` and `\\`.

### 4.2 Client -> Server commands (implemented subset)

- `/help`
- `/login "user_name"`
- `/logout`
- `/users`
- `/user "user_uuid"`
- `/send "user_uuid" "message_body"`
- `/messages "user_uuid"`

All arguments must be quoted; missing quotes are rejected.

### 4.3 Server -> Client responses/events

Success:
- `OK WELCOME`
- `OK HELP "text"`
- `OK LOGIN "user_uuid" "user_name"`
- `OK LOGOUT "user_uuid" "user_name"`
- `OK USERS_BEGIN count`
- `OK USER_ITEM "user_uuid" "user_name" status`
- `OK USERS_END`
- `OK USER "user_uuid" "user_name" status`
- `OK SEND`
- `OK MESSAGES_BEGIN count`
- `OK MESSAGE_ITEM "sender_uuid" timestamp "message_body"`
- `OK MESSAGES_END`

Errors:
- `ERR BAD_REQUEST "reason"`
- `ERR UNAUTHORIZED`
- `ERR UNKNOWN_USER "user_uuid"`
- `ERR NOT_IMPLEMENTED "command"`

Async event:
- `EVENT PRIVATE_MESSAGE "sender_uuid" "message_body"`

## 5. Authorization Rules (basic)

- `/help` is public.
- Other implemented commands require login.
- `/send` and `/messages` require the target user to exist.

## 6. Message Flow Example

1. Client A: `/login "alice"`
2. Client B: `/login "bob"`
3. Client A: `/send "bob_uuid" "hello"`
4. Server stores message, logs `server_event_private_message_sended`, sends:
   - to A: `OK SEND`
   - to B: `EVENT PRIVATE_MESSAGE "alice_uuid" "hello"`
5. Client B: `/messages "alice_uuid"` receives `OK MESSAGE_ITEM ...` entries.

## 7. Why this architecture makes sense

- The **poll + per-session state** model is aligned with the project constraints.
- It scales naturally to many clients without thread synchronization complexity.
- Command parsing and protocol framing are separated from business logic.
- Server and CLI are decoupled by a text protocol, making future feature expansion straightforward.
