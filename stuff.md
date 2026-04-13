
Date: April 13th 2026, 12:15.

==**Explanation:**==
- CLI is not implemented, but as soon as someone connects it starts a client class (doesn't know anything yet).
- Server is the core, then we have the command class which is going to manage things.
- How is the client handled?
	- When a dude from telnet connects, he sends an fd, and that fd is stored in a map with its client.
	- There's such a things as a user, the user is essentially all the private messages, where the user is connected to some teams (complicated being). The problem with it, until we don't know the user is a client, we don't add him in. 

==**Feedback:**==
- Why would command store a client?
	- Its easier, but I'll probably change that.
- If the command needs the server and the server needs the commands it becomes sketchy (forward declaration)
	- The command shouldn't need the server, it should be a handler.
- If u have another client how do u handle changing to another client?
- If 2 users call at the same time, one will wait 100%. Both should be done at the same time.
- On the execute_command you get a command (the server owns it), the instance of the command is the same for both clients (cuz they share the same server).
- The server is the only one that looks decent, other than that the command in it shouldn't be storing things, its a handler, it just receives things, do some stuff with them, and returns an output.
	- Each command should work isolated.
	- On the execute_command is the one that iterates through the different functions, instead of saving this shit just send it over, it doesn't make sense to store it in memory.Send it to one of the "handle" stuff. This will give warnings but its OK.
- Inside the instance of a Connexion, you store whether the client is logged in or not, and all of the info. Connexion (of the map) should be a **pointer**, so you can switch. Who the client is, is the client's problem.
	- The client SHOULD store everything, since it has the attributes to do so.
- Why separate the client session from the client.
	- Why have another storage of the client.
- What Oriol would do instead is to remove the vector of clients, and inside of the client, you already have a function to do all that.
- Have a middle ware between the server and the client. 
- Connexion session is the permanent info, and the client is just the connection (naming is not useful)

==**To Do:**==
- Change naming
- Connexion SHOULD store everything (as per Oriol).
- Each command should work isolated.
- execute_command should send things over instead of storing.
- Vector shouldn't be a string, could be a map with name and channel (as per Oriol).