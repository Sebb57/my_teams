# MyTeams Server Architecture Documentation

## Overview
To ensure a solid and scalable architecture for the **myTeams** project, we implemented a decoupled design. This separation of concerns allows for concurrent development, enabling team members to work on different modules without creating bottlenecks.

The server architecture is primarily divided into two functional components: the **Connection Manager** and the **Core Server Engine**.

---

## 1. System Components

### Connection Manager
The `ConnectionManager` acts as the gateway to the server. Its primary responsibility is managing the lifecycle of client connections.
* **Polling Loop:** Continuously monitors network sockets for incoming data or new connections.
* **Session Management:** Creates and maintains `UserSession` objects for every active client during runtime.

### Core Server Engine
The `Server` class serves as the orchestrator. It interacts with the `ConnectionManager` to fetch `UserSessions` that are attempting to communicate. Once a request is retrieved, the server processes it using a highly extensible **Command Design Pattern**.

---

## 2. Command Implementation & Extensibility

Our server utilizes a **Dynamic Library System** to handle client requests. This ensures that the command set is extensible and that individual commands remain independent of one another.

### The `ICommand` Interface
Developers can add new functionality by implementing the `ICommand` interface within the `src/lib` directory. At compile time, these files are transformed into shared libraries (`.so` or `.dll`).

### Command Mapping
Upon initialization, the server performs the following steps:
1.  **Dynamic Loading:** The server scans the library folder and loads each command into memory.
2.  **Command Map:** Instances of `ICommand` are stored in a `commandMap`, where the **Command Name** (e.g., `/login`, `/send`) serves as the key.
3.  **Automatic Execution:** When a client sends a request, the server uses the key to instantly retrieve and execute the associated command object.

> [!TIP]
> **Runtime Management:** Because commands are loaded as dynamic libraries, they can be unloaded from RAM at runtime. This is a critical safety feature; if a command is found to have a security vulnerability or a memory leak, it can be disabled without restarting the entire server.

---

## 3. Execution Workflow

When a command string is received from a client, the server follows a standardized execution pipeline:

1.  **Parsing:** The raw string is parsed into the command name and its subsequent arguments.
2.  **Context Construction:** The server creates a `Context` struct. This struct acts as a data container, holding:
    * The **ClientSession(s)** involved in the request.
    * The **Database Connection**, allowing the command to perform CRUD operations.
3.  **Execution:** The arguments and the `Context` struct are passed to the `execute()` method of the specific `ICommand` instance.



---

## 4. Key Advantages
* **Parallel Development:** Multiple developers can work on separate commands simultaneously by simply adding new files to the library folder.
* **Zero Dependency:** Individual commands do not rely on each other’s implementation, reducing "spaghetti code."
* **Hot-Swapping:** Commands can be added or removed dynamically, providing high availability and safety.