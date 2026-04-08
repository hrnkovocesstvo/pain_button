from flask import Flask, request, jsonify
from datetime import datetime
import pyautogui as pag        

app = Flask(__name__)

@app.route('/button', methods=['POST'])
def button():
    data = request.get_json(silent=True)
    if not data or 'event' not in data:
        return jsonify({'error': 'invalid payload'}), 400

    event = data['event']  # 'pressed' or 'released'
    ts = datetime.now().strftime('%H:%M:%S.%f')[:-3]
    print(f"[{ts}] Button {event}")

    # ── Your logic here ──────────────────────────
    if event == 'pressed':
        print("Button was pressed!")
        pag.press('space')  # Example: simulate spacebar press
    elif event == 'released':
        print("Button was released!")                     
    # ─────────────────────────────────────────────

    return jsonify({'status': 'ok'}), 200

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)