# TODO

## TODO
- [ ] rework the protocol to use | as a separator for arguments instead of spaces. (for cli to server)
- [ ] implement a sturdier protocol for argument number (from cli to server)
- [ ] login shout shout to every user that is logged in
- [ ] implement all the other team events + private message
- [x] subscription and unsubscription and display types
- [ ] link the messages in the threads
- [ ] list in the root needs to display all of the teams.


## BUGS
- [x] when a user logs out, he cannot log back in again. (probs the server does not logout the user properly, or does not remove the user from the list of logged in users)
- [x] login does not preoperly set the logged_in value apparently (according to /info)
- [ ] when i try to print anything in the cli, the first byte of the cout is lost. i have no idea why this happening and i've been looking for 3 hours.
- [ ] create a reply to a message does not seem to work.
- [ ] all of the events are broken, and print incredibly weird things.
- [ ] also the events don 't always work. very weird.
- [x] createing a reply to a thread crashes the program
