FTP architecture is partially compatible and worth reusing:

    Reuse: single-threaded poll event loop, per-client state map, command parser/dispatcher pattern, socket lifecycle management.
    Replace: FTP-specific command set, file-transfer/data-socket logic, any fork usage (forbidden here), FTP reply format/protocol assumptions.

Purpose of given_folders:

    It contains the provided MyTeams logging API headers (logging_client.h, logging_server.h) and shared library (libmyteams.so).
    This is the mandatory display/event library for the subject.
    You should integrate it under a repo-root path like libs/myteams/... and link both myteams_server and myteams_cli against it.

Implementation plan:

    Project bootstrap alignment

    Rename targets to myteams_server and myteams_cli.
    Split codebase into clear server/client binaries and shared protocol/model modules.
    Integrate provided library folder at libs/myteams and wire include/link flags in Makefile.

    Define protocol first (RFC-style doc)

    Specify message framing, command grammar, quoting rules, status/error responses, event push format, and context handling (/use).
    Define server-to-client async event messages separately from command replies.
    Lock this before heavy implementation.

    Define data model and persistence contract

    Model entities: user, team, channel, thread, reply, subscription, private message.
    Define IDs (UUID), timestamps, ownership/subscription relations, online state.
    Define save/load schema and startup/shutdown behavior.

    Refactor server core from FTP base

    Keep poll + client session map architecture.
    Introduce MyTeams session state (auth user, current context team/channel/thread).
    Add non-blocking-safe read/write buffering for command/reply/event traffic.
    Remove FTP data-channel/fork transfer architecture entirely.

    Implement server command handlers by feature groups

    Auth/user: /login, /logout, /users, /user
    Direct messaging: /send, /messages
    Team membership: /subscribe, /subscribed, /unsubscribe
    Context/resources: /use, /create, /list, /info
    Enforce permissions strictly (logged-in checks, subscription checks, scoped visibility).

    Implement event fanout logic

    Push events only to authorized recipients (logged-in, subscribed where required).
    Ensure initiator gets expected confirmation path + event behavior per subject.
    Hook every required server/client logging call at the corresponding event/action point.

    Build CLI architecture

    Input parser with strict quoted-argument validation.
    Local context tracking (/use) and command serialization to protocol.
    Response/event demux and mandatory calls to logging_client.h functions only for display.

    Persistence and recovery

    Save all required entities on clean shutdown and SIGINT.
    Load existing save file on startup and restore indexes/relations.
    Ensure private discussions and subscriptions are recovered.

    Validation and hardening

    Test multi-client concurrency with poll (no blocking hotspots).
    Validate command authorization boundaries and malformed input handling.
    Verify max length constraints and missing-quote errors.
    Verify no unauthorized event leakage.

    Cleanup and documentation

    Remove FTP-specific docs/code paths.
    Keep one architecture doc focused on MyTeams modules and flow.
    Provide final RFC-style protocol document and usage notes.
