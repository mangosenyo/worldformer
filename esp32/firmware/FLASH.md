# PlatformIO Flash Instructions

1. Install [PlatformIO](https://platformio.org/install).
   - VSCode: install the PlatformIO IDE extension
   - CLI: `pip install platformio`

2. Connect ESP32-CAM (or similar) to your computer.

3. Navigate to the firmware folder:
   ```bash
   cd firmware
   ```

4. Build and upload the firmware:
   ```bash
   pio run --target upload
   ```

5. Monitor serial output:
   ```bash
   pio device monitor
   ```

6. Edit `include/secrets.h` with your WiFi credentials and WebSocket bridge IP/port before flashing.

