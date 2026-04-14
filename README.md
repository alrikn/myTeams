# MYTEAMS




### protocol for success values.
| Code | Name | Meaning | Format | Client function |
|------|------|---------|--------|-----------------|
| 200 | `DEFAULT_SUCCESS` | Generic success. Print the raw server message as-is. | none | none |
| 201 | `LOGIN_SUCCESS` | Login succeeded. Show the user UUID and name. | `user_uuid user_name` | `client_event_logged_in` |
| 202 | `LOGOUT_SUCCESS` | Logout succeeded. Show the logout confirmation. | `user_uuid user_name` | `client_event_logged_out` |
| 203 | `USERS_DISPLAY` | Display a list of users. Used by `/users` and `/subscribed <team_uuid>`. | `user_uuid user_name user_status` | `client_print_users` |
| 204 | `USER_DISPLAY` | Display one user. Used by `/user` and `/info` on a user. | `user_uuid user_name user_status` | `client_print_user` |
| 205 | `SEND_SUCCESS` | Private message send succeeded. | none / server confirmation | none |
| 206 | `MESSAGES_DISPLAY` | Display the private messages exchanged with one user. | per-message format handled by helper | `client_private_message_print_messages` |
| 207 | `SUBSCRIBE_SUCCESS` | Subscribe to a team succeeded. | `user_uuid team_uuid` | `client_print_subscribed` |
| 208 | `SUBSCRIBED_TEAMS` | Display the list of subscribed teams. Used by `/subscribed` without arguments. | `team_uuid team_name team_description` | `client_print_teams` |
| 209 | `UNSUBSCRIBE_SUCCESS` | Unsubscribe from a team succeeded. | `user_uuid team_uuid` | `client_print_unsubscribed` |
| 210 | `USE_SUCCESS` | Context change succeeded. | none | none |
| 211 | `TEAM_CREATED` | A team was created. | `team_uuid team_name team_description` | `client_print_team_created` |
| 212 | `CHANNEL_CREATED` | A channel was created. | `channel_uuid channel_name channel_description` | `client_print_channel_created` |
| 213 | `THREAD_CREATED` | A thread was created. | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_print_thread_created` |
| 214 | `REPLY_CREATED` | A reply was created. | `thread_uuid user_uuid reply_timestamp reply_body` | `client_print_reply_created` |
| 215 | `TEAMS_DISPLAY` | Display the list of teams. Used by `/list` at root and `/subscribed`. | `team_uuid team_name team_description` | `client_print_teams` |
| 216 | `CHANNELS_DISPLAY` | Display the list of channels in the current team. | `channel_uuid channel_name channel_description` | `client_team_print_channels` |
| 217 | `THREADS_DISPLAY` | Display the list of threads in the current channel. | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_channel_print_threads` |
| 218 | `REPLIES_DISPLAY` | Display the list of replies in the current thread. | `thread_uuid user_uuid reply_timestamp reply_body` | `client_thread_print_replies` |
| 219 | `INFO_USER_DISPLAY` | Display user information. | `user_uuid user_name user_status` | `client_print_user` |
| 220 | `INFO_TEAM_DISPLAY` | Display team information. | `team_uuid team_name team_description` | `client_print_team` |
| 221 | `INFO_CHANNEL_DISPLAY` | Display channel information. | `channel_uuid channel_name channel_description` | `client_print_channel` |
| 222 | `INFO_THREAD_DISPLAY` | Display thread information. | `thread_uuid user_uuid thread_timestamp thread_title thread_body` | `client_print_thread` |
