## Overview

A fractional brownian motion-based infinite terrain generator with ray-marched atmospheric rendering and SSR that uses LOD, plane chunking, frustum culling, and terrain pre-computation in order to run at 25-30 FPS on my laptop's 4070. It also uses shell texturing for rendering grass, sum of sines to render water, basic local player collision physics, and many different levels of perlin noise to create different geological features. There are parameters for almost every aspect of the rendering and terrain.

This project is an extension of another project I made for the Acerole Dirt Jam (https://itch.io/jam/acerola-dirt-jam), a terrain generation-themed game jam taking place over one month. My original project is here: https://github.com/JordanJRead/DirtJamSubmission.

Skybox(es) for debug mode from https://assetstore.unity.com/packages/2d/textures-materials/sky/allsky-free-10-sky-skybox-set-146014
### Controls
WASD for movement, space to go up, left shift or C to go down, H to toggle the GUI, R to toggle the cursor, P to take a screenshot (saved to ./photos/), and hold Q and E to change the camera's speed.
### Images

<img width="1920" height="1080" alt="daytime" src="https://github.com/user-attachments/assets/9a50fbfb-a096-4b10-a6f0-7fd0a5c58180" />

<img width="1920" height="1080" alt="nighttime" src="https://github.com/user-attachments/assets/4dca5097-69cf-48e5-a2d7-3cd9d07cf738" />

<img width="1920" height="1080" alt="sunset" src="https://github.com/user-attachments/assets/ff9d57d3-5c07-44f5-93f6-493996c38fd9" />

<img width="1920" height="1080" alt="sunset_lighting" src="https://github.com/user-attachments/assets/85588d75-aba2-4372-8856-0f99e107b621" />

<img width="1920" height="1080" alt="daytime_grass" src="https://github.com/user-attachments/assets/dcbf152f-0ed6-44f2-ad6f-040f1571363e" />

<img width="1920" height="1080" alt="daytime_mountain" src="https://github.com/user-attachments/assets/71182239-91e9-4aa4-90bb-1fa1d23cf65a" />

<img width="1920" height="1080" alt="sunset_river_bloom" src="https://github.com/user-attachments/assets/38aea5b2-b97a-4669-bfb5-7ed35d32d804" />

<img width="1920" height="1080" alt="night_moon_river" src="https://github.com/user-attachments/assets/b6e8c66f-eef8-4467-b0fe-63f6f6b10926" />

<img width="1920" height="1080" alt="sun_lake" src="https://github.com/user-attachments/assets/aa21d7ca-afb2-4102-94f9-169488acc519" />

<img width="1920" height="1080" alt="moon_lake" src="https://github.com/user-attachments/assets/604c309c-87ec-45b1-8100-43424fc69954" />

<img width="1920" height="1080" alt="pixels" src="https://github.com/user-attachments/assets/4331ac3b-c0cf-45e7-84fa-babbf5ae4b87" />

<img width="1920" height="1080" alt="daytime_sprawling" src="https://github.com/user-attachments/assets/84589070-7e34-480b-869e-d2e03fb6b1d9" />

<img width="1920" height="1080" alt="sunset_sprawling" src="https://github.com/user-attachments/assets/f6433a91-cc35-418c-9599-03e2d31af669" />

<img width="1920" height="1080" alt="nighttime_sprawling" src="https://github.com/user-attachments/assets/3f9211a3-b60e-48b8-8fe2-b514ae5104f2" />

All of the above images, except for the last three, give me 25-30 FPS

<img width="1920" height="1080" alt="debug" src="https://github.com/user-attachments/assets/a06a0b83-a6fe-45cd-a05a-6f2ae8b3f0d3" />

<img width="1920" height="1080" alt="ui_jumpscare" src="https://github.com/user-attachments/assets/2c497f69-f4bd-42ba-b6ad-95ca97be7266" />


