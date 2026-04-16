# TODO

## TODO
- [ ] rework the protocol to use | as a separator for arguments instead of spaces. (for cli to server)
- [ ] implement a sturdier protocol for argument number (from cli to server)
- [ ] login shout shout to every user that is logged in
- [ ] implement all the other team events + private message
- [x] subscription and unsubscription and display types
- [ ] link the messages in the threads


## BUGS
- [ ] when a user logs out, he cannot log back in again. (probs the server does not logout the user properly, or does not remove the user from the list of logged in users)
- [x] logout appears twice. i thought i fixed this
- [ ] login does not preoperly set the logged_in value apparently (according to /info)
- [x] SUCCESS_RESPONSE 208 (SUBSCRIBED_DISPLAY) is completely wrong and tries to do 2 things at once. we need to fix it.
- [x] send_reply adds a space between the command and the first argument
- [ ] when i try to print anything in the cli, the first byte of the cout is lost. i have no idea why this happening and i've been looking for 3 hours.
- [ ] crash when they input wrong num of arguments. have the cli check the user input
