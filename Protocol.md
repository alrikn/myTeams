# This is the protoicol for return values.

TODO: define values in a nice pretty way

HELP
- 200: list of commands and their description
LOGIN
- 201: user_uuid user_name -> client_event_logged_in(user_uuid, user_name)
LOGOUT
- 200: user_uuid user_name -> client_event_logged_out(user_uuid, user_name)
USERS
- 200: one line per user: user_uuid user_name user_status -> client_print_user(user_uuid, user_name, user_status)
USER
- 200: user_uuid user_name user_status -> client_print_user(user_uuid, user_name, user_status)
- 404: unknow user -> client_error_unknow_user(user_uuid)
SEND
- 200: success
- 404: unknow user -> client_error_unknow_user(user_uuid)
MESSAGES
- 200:
- 404:
SUBSCRIBE
- 200:
- 404:
SUBSCRIBED
- 200:
- 404:
UNSUBSCRIBE
- 200:
- 404:
USE
- 200:
CREATE
- 200:
- 404:
LIST
- 200:
- 404:
INFO
- 200:
- 404:
