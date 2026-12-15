<div align="center">

# 💬 myTeams

**A collaborative messaging server and CLI client written in C++20**

Teams · Channels · Threads · Replies · Private messages, all over TCP

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)
![Clang](https://img.shields.io/badge/compiler-clang%2B%2B-262D3A?logo=llvm&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Linux-FCC624?logo=linux&logoColor=black)
![Epitech](https://img.shields.io/badge/Epitech-G--NWP--400-0A66C2)

</div>

---

## 📖 Table of contents

- [Overview](#-overview)
- [Features](#-features)
- [Getting started](#-getting-started)
- [Usage](#-usage)
- [Commands](#-commands)
- [Protocol](#-protocol)
- [Project structure](#-project-structure)

## 🔭 Overview

myTeams is a lightweight take on a team messaging app. It has two binaries:

| Binary | Role |
|--------|------|
| `myteams_server` | Handles many clients at once with a single `poll()` loop, stores every user, team, channel, thread and message, and saves it all to `myteams_server_state.json` |
| `myteams_cli` | Interactive command-line client that sends commands to the server and shows responses and real-time events |

Data is organized as a hierarchy:

```
Team
 └── Channel
      └── Thread
           └── Reply
```

## ✨ Features

- 🔐 **Login / logout** with UUID-identified users
- 👥 **Teams** you can create, subscribe to and unsubscribe from
- 📺 **Channels**, **threads** and **replies** inside teams
- ✉️ **Private messages** between users
- 🔔 **Real-time events**: new messages, teams, channels, threads and replies are pushed to the users concerned
- 💾 **Persistence**: the server state survives restarts (JSON)
- 📡 **Numeric response protocol** (2xx / 3xx / 4xx / 5xx)

## 🚀 Getting started

### Requirements

- `clang++` with C++20 support
- `libuuid` (`uuid-dev` on Debian/Ubuntu, `libuuid-devel` on Fedora)
- `make`

### Build

```bash
make            # build myteams_server and myteams_cli
make binary     # same, with an rpath so the binaries find libmyteams.so on their own
make clean      # remove object files
make fclean     # remove object files and binaries
make re         # full rebuild
```

> [!NOTE]
> Unless you build with `make binary`, the logging library must be on the loader path:
> ```bash
> export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$(pwd)/libs/myteams
> ```

## 🕹️ Usage

```bash
# Start the server
./myteams_server <port>

# Connect a client
./myteams_cli <ip> <port>
```

Example:

```bash
./myteams_server 4242
./myteams_cli 127.0.0.1 4242
```

## 🧾 Commands

Arguments are wrapped in double quotes.

| Command | Description |
|---------|-------------|
| `/help` | Show help |
| `/login ["user_name"]` | Log in as a user |
| `/logout` | Log out |
| `/users` | List every user on the server |
| `/user ["user_uuid"]` | Show details of one user |
| `/send ["user_uuid"] ["message_body"]` | Send a private message |
| `/messages ["user_uuid"]` | List private messages with a user |
| `/subscribe ["team_uuid"]` | Subscribe to a team's events |
| `/subscribed ?["team_uuid"]` | List subscribed teams, or users subscribed to a team |
| `/unsubscribe ["team_uuid"]` | Unsubscribe from a team |
| `/use ?["team_uuid"] ?["channel_uuid"] ?["thread_uuid"]` | Set the command context |
| `/create` | Create a team, channel, thread or reply, depending on context |
| `/list` | List teams, channels, threads or replies, depending on context |
| `/info` | Show the current user, team, channel or thread, depending on context |

### Context

`/create`, `/list` and `/info` depend on the context set with `/use`:

| Context | `/create` | `/list` | `/info` |
|---------|-----------|---------|---------|
| *(none)* | `["team_name"] ["team_description"]` | teams | current user |
| team | `["channel_name"] ["channel_description"]` | channels | current team |
| team + channel | `["thread_title"] ["thread_message"]` | threads | current channel |
| team + channel + thread | `["comment_body"]` | replies | current thread |

## 📡 Protocol

The server answers every command with a numeric code, followed by arguments separated by `|`.
The full specification is in [`Protocol.md`](Protocol.md).

<details>
<summary><b>✅ 2xx: Success</b></summary>

| Code | Name | Meaning | Format | Client function |
|------|------|---------|--------|-----------------|
| 200 | `DEFAULT_SUCCESS` | Generic success: print the server message as-is | none | none |
| 201 | `LOGIN_SUCCESS` | Login succeeded | `user_uuid user_name` | `client_event_logged_in` |
| 202 | `LOGOUT_SUCCESS` | Logout succeeded | `user_uuid user_name` | `client_event_logged_out` |
| 203 | `USERS_DISPLAY` | List of users (`/users`, `/subscribed <team>`) | `user_uuid user_name user_status` | `client_print_users` |
| 204 | `USER_DISPLAY` | One user (`/user`, `/info`) | `user_uuid user_name user_status` | `client_print_user` |
| 205 | `SEND_SUCCESS` | Private message sent | none | none |
| 206 | `MESSAGES_DISPLAY` | Private messages with one user | per message | `client_private_message_print_messages` |
| 207 | `SUBSCRIBE_SUCCESS` | Subscribed to a team | `user_uuid team_uuid` | `client_print_subscribed` |
| 208 | `SUBSCRIBED_TEAMS` | Subscribed teams (`/subscribed`) | `team_uuid team_name team_description` | `client_print_teams` |
| 209 | `UNSUBSCRIBE_SUCCESS` | Unsubscribed from a team | `user_uuid team_uuid` | `client_print_unsubscribed` |
| 210 | `USE_SUCCESS` | Context changed | none | none |
| 211 | `TEAM_CREATED` | Team created | `team_uuid team_name team_description` | `client_print_team_created` |
| 212 | `CHANNEL_CREATED` | Channel created | `channel_uuid channel_name channel_description` | `client_print_channel_created` |
| 213 | `THREAD_CREATED` | Thread created | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_print_thread_created` |
| 214 | `REPLY_CREATED` | Reply created | `thread_uuid user_uuid reply_timestamp reply_body` | `client_print_reply_created` |
| 215 | `TEAMS_DISPLAY` | List of teams | `team_uuid team_name team_description` | `client_print_teams` |
| 216 | `CHANNELS_DISPLAY` | Channels in the current team | `channel_uuid channel_name channel_description` | `client_team_print_channels` |
| 217 | `THREADS_DISPLAY` | Threads in the current channel | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_channel_print_threads` |
| 218 | `REPLIES_DISPLAY` | Replies in the current thread | `thread_uuid user_uuid reply_timestamp reply_body` | `client_thread_print_replies` |
| 219 | `INFO_USER_DISPLAY` | User information | `user_uuid user_name user_status` | `client_print_user` |
| 220 | `INFO_TEAM_DISPLAY` | Team information | `team_uuid team_name team_description` | `client_print_team` |
| 221 | `INFO_CHANNEL_DISPLAY` | Channel information | `channel_uuid channel_name channel_description` | `client_print_channel` |
| 222 | `INFO_THREAD_DISPLAY` | Thread information | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_print_thread` |

</details>

<details>
<summary><b>🔔 3xx: Asynchronous events</b></summary>

Events can arrive at any time, separately from the client's own commands.

| Code | Event | Format | Client function |
|------|-------|--------|-----------------|
| 300 | Private message received | `user_uuid message_body` | `client_event_private_message_received` |
| 301 | New reply in a subscribed thread | `team_uuid thread_uuid user_uuid reply_body` | `client_event_thread_reply_received` |
| 302 | New team created (sent to every logged-in user) | `team_uuid team_name team_description` | `client_event_team_created` |
| 303 | New channel in a subscribed team | `channel_uuid channel_name channel_description` | `client_event_channel_created` |
| 304 | New thread in a subscribed channel | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_event_thread_created` |

</details>

<details>
<summary><b>❌ 4xx / 5xx: Errors</b></summary>

| Code | Meaning | Format | Client function |
|------|---------|--------|-----------------|
| 400 | Generic failure | none | none |
| 401 | Not logged in, or not allowed | none | `client_error_unauthorized` |
| 404 | Unknown command | none | none |
| 405 | Wrong arguments | none | none |
| 409 | Resource already exists | none | `client_error_already_exist` |
| 410 | Unknown user | `user_uuid` | `client_error_unknown_user` |
| 411 | Unknown team | `team_uuid` | `client_error_unknown_team` |
| 412 | Unknown channel | `channel_uuid` | `client_error_unknown_channel` |
| 413 | Unknown thread | `thread_uuid` | `client_error_unknown_thread` |
| 414 | Unknown message | `message_uuid` | none |
| 501 | Command not implemented | none | none |

</details>

## 🗂️ Project structure

```
.
├── include/              # Headers (Server, CLI, Parser, Command, ...)
├── libs/myteams/         # Provided logging library (libmyteams.so + headers)
├── src/
│   ├── server/           # Server: poll loop, client manager, commands, persistence
│   ├── cli/              # Client: parser, response handler, success / error printers
│   └── common/           # Code shared by both (parser, base64)
├── Protocol.md           # Full protocol specification
└── Makefile
```
