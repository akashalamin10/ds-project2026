# API Reference

Base URL: `http://localhost:8080` (or your deployed backend URL)

## Students (BST + Hash Table)
- `GET /api/students` — list all, sorted by roll number
- `GET /api/students/:id` — get one by ID
- `POST /api/students` — body: `{ "roll_no": 101, "name": "...", "department": "...", "gpa": 3.5 }`
- `DELETE /api/students/:id`

## Undo (Stack)
- `POST /api/undo`

## Attendance (Doubly Linked List)
- `GET /api/attendance/:studentId`
- `POST /api/attendance/:studentId` — body: `{ "date": "2026-01-05", "present": true }`

## Admissions (Queue)
- `GET /api/admissions`
- `POST /api/admissions` — body: `{ "name": "...", "department": "...", "gpa": 3.5 }`
- `POST /api/admissions/process` — dequeues front applicant, creates a student

## Rankings (Max Heap)
- `GET /api/rankings?limit=10`

## Search (Trie)
- `GET /api/search?prefix=nus`

## Duty Rotation (Circular Queue)
- `POST /api/duty` — body: `{ "name": "..." }`
- `GET /api/duty/next`

## Courses (Graph + BFS)
- `GET /api/courses`
- `POST /api/courses/prereq` — body: `{ "course_id": 4, "prereq_id": 1 }`
- `GET /api/courses/:id/prereqs`

## Health
- `GET /health`
