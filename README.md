# Student Management System — C Engine + Cyber UI + Firestore Persistence

A student management system where every core feature is backed by a
real data structure implemented in pure C, exposed as a REST API,
persisted through Firestore, with a cyberpunk-themed dashboard and a
light-themed login page, all wired to Firebase Authentication.

## Structure

```
student-management-system/
├── backend/          C REST API server (raw sockets, cJSON, libcurl)
├── frontend/          index.html (login) + app.html (cyber dashboard)
├── docs/               architecture, API reference, DS-to-feature mapping
└── firestore.rules      reference security rules for the students collection
```

## What's implemented

Linked list, doubly linked list, stack, queue, circular queue, BST,
max heap, hash table, trie, graph with BFS, merge sort, quicksort,
binary search, and linear search — each wired to a real feature:
enrollment, attendance, undo, admissions, duty rotation, merit
ranking, name search, course prerequisites. See `docs/ds-mapping.md`.

Student records now persist through Firestore (optional — falls back
to in-memory seed data if not configured). See "Persistence" below.

## Running locally

### Backend
```
cd backend
make
./sms_server 8080
```
Seed data loads automatically if Firestore isn't configured.

### Frontend
```
cd frontend
python3 -m http.server 5500
```
Open `http://localhost:5500`.

Before anything works, fill in `frontend/js/firebase-config.js` with
your own Firebase project's config (Authentication → Email/Password
must be enabled), and confirm `window.SMS_API_BASE_URL` points at
wherever your backend actually runs.

## Persistence (Firestore)

By default the backend is fully in-memory — restart it and it's back
to the seed data. To persist real data:

1. In the Firebase console → **Firestore Database** → **Rules**,
   paste the contents of `firestore.rules` at the repo root and
   publish. This allows the backend to read/write without OAuth,
   which keeps the C implementation simple — acceptable for a
   coursework/demo project, **not** for production data.
2. Set the environment variable `FIRESTORE_PROJECT_ID` on your
   backend host (e.g. Render → your service → Environment) to your
   Firebase project ID.
3. Redeploy. New students are written to Firestore on every add and
   removed on every delete; on startup the server loads existing
   students from Firestore instead of reseeding, unless Firestore is
   empty or unreachable.

## Deploying

- **Backend**: push to GitHub, then on [Render](https://render.com):
  **New → Web Service** → connect the repo → set **Root Directory**
  to `backend` → **Instance Type: Free** → Deploy. Render auto-reads
  `backend/Dockerfile`.
- **Frontend**: `cd frontend && firebase deploy --only hosting`
  (requires `npm install -g firebase-tools` and `firebase login`
  once, then `firebase init hosting` the first time — public
  directory `.`, not a single-page app, no GitHub auto-deploy).

Full details in `docs/architecture.md`.

## Tests
```
cd backend
gcc -Isrc -Ivendor tests/test_bst.c src/data_structures/bst.c src/data_structures/hash_table.c src/models/student.c -o /tmp/test_bst && /tmp/test_bst
gcc -Isrc -Ivendor tests/test_heap_trie.c src/data_structures/heap.c src/data_structures/trie.c src/models/student.c -o /tmp/test_heap_trie && /tmp/test_heap_trie
```
