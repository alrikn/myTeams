# TODO

## TODO
- [ ] rework the protocol to use | as a separator for arguments instead of spaces. (for cli to server)
- [ ] implement a sturdier protocol for argument number (from cli to server)
- [ ] login shout shout to every user that is logged in
- [ ] implement all the other team events + private message
- [x] subscription and unsubscription and display types


## BUGS
- [x] when a user logs out, he cannot log back in again. (probs the server does not logout the user properly, or does not remove the user from the list of logged in users)
- [ ] login does not preoperly set the logged_in value apparently (according to /info)
- [ ] when i try to print anything in the cli, the first byte of the cout is lost. i have no idea why this happening and i've been looking for 3 hours.
- [ ] whne i do /info it shows user as non logged in even though they are loginned in 
- [ ] the oumili faield bc it fails to compile wihth make, i want this thigns to be its own separta flaf, when the cmd make is done the flag is ignored but whne i we do make binary its taken into account (for us to test)
