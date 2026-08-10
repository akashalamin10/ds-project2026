# Architecture

```
Browser (Cyber UI)
   |
   |-- Firebase Auth SDK ---------> Firebase (login/signup sessions)
   |
   `-- fetch() REST calls --------> C Backend (raw POSIX sockets, port 8080)
                                        |
                                        `-- In-memory Store
                                             - Hash Table   (by student ID)
                                             - BST          (by roll number)
                                             - Linked List  (enrollment order)
                                             - Doubly List  (attendance)
                                             - Stack        (undo)
                                             - Queue        (admissions)
                                             - Circular Q   (duty rotation)
                                             - Max Heap     (merit ranking)
                                             - Trie         (name search)
                                             - Graph        (prerequisites)
```

The C backend has no external HTTP library dependency — it implements
the HTTP/1.1 request line, headers, and body parsing directly over
POSIX sockets, with one thread per connection. JSON is handled via a
vendored copy of cJSON (single-file, no system dependency).

Firebase is used only for authentication on the frontend. All student
data lives in the C server's memory and is rebuilt from the seed data
on restart — swap `store_seed()` in `store.c` for persistence logic
(e.g. periodic dump to a file or a database) if you need data to
survive restarts.

## Deployment

- **Backend**: build the Docker image in `backend/Dockerfile` and
  deploy to Render, Railway, or any host that runs a container and
  exposes a TCP port. The server reads the `PORT` environment
  variable if set.
- **Frontend**: static files, deploy `frontend/` to Firebase Hosting
  (`firebase deploy` from inside `frontend/`) or any static host.
  Update `window.SMS_API_BASE_URL` in `js/firebase-config.js` to
  point at your deployed backend URL.
