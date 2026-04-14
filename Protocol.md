# This is the protoicol for return values.

TODO: define values in a nice pretty way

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
SEND
MESSAGES
SUBSCRIBE
SUBSCRIBED
UNSUBSCRIBE
USE
CREATE
LIST
INFO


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



## Incorrect return values and their details
