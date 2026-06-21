🔥 Fire & Smoke Detection System (AIoT)

A real-time fire and smoke detection system that combines a custom-trained YOLOv8 model with an ESP32 microcontroller to trigger a buzzer alarm and send a WhatsApp alert automatically. This is an AIoT project: the AI model makes the detection decision, and the connected hardware acts on it in the real world.

How It Works

A laptop camera streams video to a Python script, which runs each frame through a YOLOv8n model trained to detect fire and smoke. When a detection's confidence passes 0.6, the script sends an HTTP GET request to the ESP32 at its /fire route. The ESP32 receives that request and immediately turns on a buzzer connected to GPIO pin 4 for 2 seconds, while also sending an HTTP POST request to the CallMeBot API, which delivers a WhatsApp message ("Fire detected 🔥") to a configured phone number. The ESP32 then replies back to the Python script with an HTTP 200 response. A 5-second cooldown in the script prevents the same fire event from triggering repeated alerts.

Python Script (YOLO) → HTTP GET /fire → ESP32 → Buzzer (GPIO 4)
                                              → CallMeBot API → WhatsApp message

Model Details

Model: YOLOv8n (Ultralytics nano variant), trained on 2 classes (smoke, fire) using the Smoke Fire Detection YOLO dataset from Kaggle. Trained for 15 epochs at 640x640 resolution, batch size 16, on a Tesla T4 GPU. Image-label pairs were visually verified before training by drawing the YOLO-format bounding boxes back onto sample images.

Project Structure

Smoke-Fire-Detection-YOLO.ipynb trains the model from the Kaggle dataset. fire.py runs on the laptop, handling the camera feed, YOLO inference, and the trigger request to the ESP32. fire.ino is the ESP32 firmware, handling the buzzer and the WhatsApp alert via CallMeBot.

Setup

Train the model using the notebook, or place your own best.pt weights in the project root. In fire.ino, fill in your Wi-Fi SSID, password, phone number, and CallMeBot API key, then flash it to the ESP32 and copy the IP address from the Serial Monitor. In fire.py, set ESP_IP to that address. Then run:

bashpip install ultralytics opencv-python requests
python fire.py

Press q to quit the camera window.



Never commit real Wi-Fi credentials, phone numbers, or API keys to a public repo. fire.ino uses placeholders — replace them locally only.

Full Write-Up

A detailed PDF report with architecture and communication-flow diagrams is included: Fire_Smoke_Detection_AIoT_Project.pdf
