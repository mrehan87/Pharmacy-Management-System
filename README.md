# MedStock — Pharmacy Inventory Management System

A university OOP project scaffold with a professional HTML/CSS/JavaScript frontend and a planned C++ file-handling backend.

## Requirements
- VS Code
- A modern browser
- C++ compiler (GCC/MinGW recommended)
- Later backend phase: a small C++ HTTP server/API library to connect the browser frontend to C++

## Run the frontend preview
1. Open the `frontend` folder in VS Code.
2. Open `index.html` in a browser, or use the VS Code Live Server extension.
3. Navigate using the sidebar.
4. Add/edit/delete medicine records, add suppliers, restock items, and try the sample billing flow.

## Important current limitation
The included frontend is a working UI demonstration. Its sample data is held in JavaScript memory and resets when the page is refreshed. It is NOT yet connected to C++ and does NOT yet save records permanently. The next phase will implement C++ classes, file persistence, and HTTP API endpoints.

## Backend build status
The C++ headers and selected class implementations are starter scaffolding, not a completed server. `Inventory.cpp`, a build configuration, validation, and HTTP integration will be added in the backend phase.

## Planned data format
Use pipe-delimited text records:
`MED-001|Paracetamol 500mg|Tablet|8|25|10|2027-03-15|HealthPlus Distributors`

Avoid putting the `|` character inside stored field values unless escaping is implemented.
