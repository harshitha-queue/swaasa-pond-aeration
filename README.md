# SWAASA 2.0: Smart IoT Retrofit for Fish Pond Aeration Management
Built for the MakeforMysore challenge (Fish Seed Farm, Budanur, Mandya).

## Live Links
- **Software Dashboard:** https://aerator-watch--3542fhuy.preview.emergentagent.com/
- - **3D Hardware Simulation (Live):** https://harshitha-queue.github.io/swaasa-pond-aeration/budanur_pond_aeration_3d_simulator.html
- **Wokwi Circuit Simulation:** Use `sketch.ino` and `diagram.json` on wokwi.com

## What's Inside
- `sketch.ino` – ESP32 firmware with DO hysteresis (`<4.5 mg/L` ON, `>=6.0 mg/L` OFF) and high-temperature safeguard (`>32°C`)
- `diagram.json` – Ready-to-import Wokwi circuit wiring
- `budanur_aeration_3d.html` – Interactive 3D digital twin of the pond, solar buoy, paddle-wheel aerator, and shoreline controller
