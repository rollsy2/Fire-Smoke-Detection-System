import cv2
import requests
from ultralytics import YOLO
import time

model = YOLO("best.pt")
ESP_IP = "ESP32 IP Address"

# Open laptop cameraq
cap = cv2.VideoCapture(0)

# Optional resolution
cap.set(3, 1280)
cap.set(4, 720)

fire_sent = False
last_fire_time = 0
cooldown = 5  # seconds between alerts

while True:

    ret, frame = cap.read()
    if not ret:
        break

    # Run YOLO inference
    results = model(frame)

    fire_detected = False

    for r in results:
        for box in r.boxes:

            conf = float(box.conf)

            # confidence threshold
            if conf > 0.6:
                fire_detected = True

    # Send signal to ESP32
    if fire_detected:

        current_time = time.time()

        if not fire_sent or (current_time - last_fire_time > cooldown):

            try:
                requests.get(ESP_IP, timeout=1)
                print("🔥 Fire detected → Signal sent to ESP32")

            except:
                print("⚠ Could not connect to ESP32")

            fire_sent = True
            last_fire_time = current_time

    else:
        fire_sent = False

    # Draw boxes
    annotated_frame = results[0].plot()

    # Show camera
    cv2.imshow("Fire Detection - YOLO", annotated_frame)

    # Press Q to exit
    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

cap.release()
cv2.destroyAllWindows()