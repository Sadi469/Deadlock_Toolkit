# Architecture

The project has two demonstration interfaces:
- C terminal application: input.c reads manual/file data; validation.c checks constraints and computes Need; banker.c performs safety/request logic; detection.c performs multi-instance detection using the Request matrix; main.c coordinates the menu.
- Browser simulator: index.html defines the page, style.css styles it, and app.js handles user interaction and browser-side simulation.

The browser simulator is currently independent JavaScript logic, not connected to the C executable through an API. Do not describe it as a live C-backed frontend until an API bridge is implemented.
