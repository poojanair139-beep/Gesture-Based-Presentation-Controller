import socket
import pyautogui

HOST = "0.0.0.0"
PORT = 5000

server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

server.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

server.bind((HOST, PORT))

server.listen(1)

print("Waiting for ESP32 connection...")

while True:

    conn, addr = server.accept()

    print(f"Connected by {addr}")

    try:

        while True:

            data = conn.recv(1024)

            if not data:
                print("ESP32 disconnected")
                break

            command = data.decode().strip()

            print("Received:", command)

            # ================= NEXT =================
            if command == "NEXT":
                pyautogui.press("right")

            # ================= PREVIOUS =================
            elif command == "PREV":
                pyautogui.press("left")

            # ================= ENTER =================
            elif command == "ENTER":
                pyautogui.press("enter")

            # ================= ZOOM IN =================
            elif command == "ZOOM_IN":
                pyautogui.hotkey("ctrl", "+")

            # ================= ZOOM OUT =================
            elif command == "ZOOM_OUT":
                pyautogui.hotkey("ctrl", "-")

    except Exception as e:
        print("Error:", e)

    finally:
        conn.close()