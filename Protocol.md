# This is the protocol for return values.

Messsages from the server to the cli will be separated by | to define the different arguments

TODO: do the same for cli to server commands

## correct return values of each command

HELP
- 200:

LOGIN
- 201

LOGOUT
- 202

USERS
- 203

USER
- 204

SEND
- 205

MESSAGES
- 206

SUBSCRIBE
- 207

SUBSCRIBED
- 208

UNSUBSCRIBE
- 209

USE
- 210

CREATE
- 211
- 212
- 213
- 214

LIST
- 215
- 216
- 217
- 218

INFO
- 204
- 219
- 220
- 221
- 222

### Details of each correct return value

HOW this works:
- return code
  - details
  - format
  - client logging function called


- 200
  - Normal succes, do not perform anything and simply display the messsage returned by the server
  - no format
  - no specific client event
- 201
  - Login succes, display a message confirming the login and showing the user uuid
  - user_uuid user_name
  - client_event_logged_in
- 202
  - Logout succes, display a message confirming the logout
  - user_uuid user_name
  - client_event_logged_out
- 203
  - Display the list of users, for each user display a line with the format "user_uuid user_name user_status", users statues being 0 for offline and 1 for online
  - user_uuid user_name user_status
  - client_print_user(user_uuid, user_name, user_status)

- 204
  - Display one user
  - user_uuid user_name user_status
  - client_print_user

- 205
  - Private message sent successfully
  - no format
  - no specific client event

- 206
  - Display the list of messages exchanged with a user
  - sender_uuid message_timestamp message_body
  - client_private_message_print_messages

- 207
  - Subscribe to a team successfully
  - user_uuid team_uuid
  - client_print_subscribed

- 208
  - Display the list of subscribed teams, or the list of users subscribed to a team depending on the command context
  - team_uuid team_name team_description or user_uuid user_name user_status
  - client_print_teams or client_print_users

- 209
  - Unsubscribe from a team successfully
  - user_uuid team_uuid
  - client_print_unsubscribed

- 210
  - Context change succeeded
  - no format
  - no specific client event

- 211
  - Create a team successfully
  - team_uuid team_name team_description
  - client_print_team_created

- 212
  - Create a channel successfully
  - channel_uuid channel_name channel_description
  - client_print_channel_created

- 213
  - Create a thread successfully
  - thread_uuid user_uuid thread_timestamp thread_title thread_body
  - client_print_thread_created

- 214
  - Create a reply successfully
  - thread_uuid user_uuid reply_timestamp reply_body
  - client_print_reply_created

- 215
  - Display the list of teams
  - team_uuid team_name team_description
  - client_print_teams

- 216
  - Display the list of channels
  - channel_uuid channel_name channel_description
  - client_team_print_channels

- 217
  - Display the list of threads
  - thread_uuid user_uuid thread_timestamp thread_title thread_body
  - client_channel_print_threads

- 218
  - Display the list of replies
  - thread_uuid user_uuid reply_timestamp reply_body
  - client_thread_print_replies

- 219
  - Display the information of one user
  - user_uuid user_name user_status
  - client_print_user

- 220
  - Display the information of one team
  - team_uuid team_name team_description
  - client_print_team

- 221
  - Display the information of one channel
  - channel_uuid channel_name channel_description
  - client_print_channel

- 222
  - Display the information of one thread
  - thread_uuid user_uuid thread_timestamp thread_title thread_body
  - client_print_thread

- 300

  - A private message has been received
  - user_uuid message_body
  - `client_event_private_message_received`

- 301

  - A new reply has been created in a thread you are subscribed to
  - team_uuid thread_uuid user_uuid reply_body
  - `client_event_thread_reply_received`

- 302

  - A new team has been created (broadcast to all logged users)
  - team_uuid team_name team_description
  - `client_event_team_created`

- 303

  - A new channel has been created in a team you are subscribed to
  - channel_uuid channel_name channel_description
  - `client_event_channel_created`

- 304

  - A new thread has been created in a channel you are subscribed to
  - thread_uuid user_uuid thread_timestamp thread_title thread_body
  - `client_event_thread_created`

## Notes about events

- Event codes (300+) are asynchronous and must be handled independently of client commands.
- They should trigger only "client_event_*" functions.
- They may be received at any time while the client is running.


## Incorrect return values and their details

### Details of each incorrect return value

HOW this works:
- return code
  - details
  - format
  - client logging function called

- 400
  - Generic failure, do not perform anything and simply display the error returned by the server
  - no format
  - no specific client event

- 401
  - The command requires a logged-in user, or the current user is not allowed to perform the action
  - no format
  - client_error_unauthorized

- 404
  - The command name is invalid or unknown
  - no format
  - no specific client event

- 405
  - The command received the wrong number of arguments or arguments with an invalid format
  - no format
  - no specific client event

- 409
  - The resource already exists
  - no format
  - client_error_already_exist

- 410
  - The requested user does not exist
  - user_uuid
  - client_error_unknown_user

- 411
  - The requested team does not exist
  - team_uuid
  - client_error_unknown_team

- 412
  - The requested channel does not exist
  - channel_uuid
  - client_error_unknown_channel

- 413
  - The requested thread does not exist
  - thread_uuid
  - client_error_unknown_thread

- 414
  - The requested message does not exist
  - message_uuid
  - no specific client event

- 501
  - The command is not implemented on the server
  - no format
  - no specific client event
