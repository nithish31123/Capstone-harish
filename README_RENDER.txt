BUS FARE & PASSENGER SUMMARY — C-ONLY RENDER HOSTING PACKAGE

This package keeps the website server, fare calculations, validation, and page
generation in C. The C program emits HTML and CSS for the browser. It does not
use JavaScript, PHP, Python, or Node.js.

FILES
- bus_fare_website.c : Linux/POSIX C web server
- Dockerfile         : builds and runs the C program in a Linux container
- render.yaml        : optional Render service configuration

TEST LOCALLY (Linux / WSL)
1. Open a terminal in this folder.
2. Compile:
   gcc -std=c11 -Wall -Wextra -O2 bus_fare_website.c -o bus_fare_website
3. Run:
   PORT=8088 ./bus_fare_website
4. Open http://localhost:8088
Stop with Ctrl+C.

HOST ON RENDER
1. Create/sign in to GitHub and create a new repository.
2. Upload these three files to the repository root:
   bus_fare_website.c, Dockerfile, render.yaml
3. Sign in at https://render.com/ and connect your GitHub account.
4. In Render, choose New > Blueprint (or create a Web Service using the
   repository and Docker runtime).
5. If using Blueprint, select the repository containing render.yaml.
   If creating manually, select Docker as the runtime.
6. Deploy. Render builds the Docker image and starts the C server.
7. When deployment succeeds, open the *.onrender.com URL shown on the
   Render service page.

IMPORTANT
- This Render package is Linux-compatible; the Windows Winsock source is not.
- The server reads Render's PORT environment variable and binds to 0.0.0.0.
- Keep the GitHub repository public if using a hosting workflow that requires
  public source, or use private-repository access through your account.
- Free hosting availability, sleep behavior, and limits can change; check
  Render's current plan details before relying on it for continuous service.
- Do not upload passwords, API keys, or private personal information.
