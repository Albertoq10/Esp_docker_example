from flask import Flask, request, jsonify, render_template_string

app = Flask(__name__)

# almacena valores
latest_data = {
    "pot_value": None,
    "voltage": None
}

HTML_PAGE = """
<!doctype html>
<html>
  <head>
    <meta charset="utf-8">
    <title>Pot ESP32</title>
    <style>
      body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; }
      .value { font-size: 3rem; margin: 10px 0; }
      .label { font-size: 1.2rem; color: #666; }
    </style>
  </head>
  <body>
    <h1>Lectura de pot (ESP32)</h1>
    <div class="label">Valor ADC:</div>
    <div class="value" id="adc">-</div>
    <div class="label">Voltaje aproximado:</div>
    <div class="value" id="volt">- V</div>

    <script>
      async function updateValues() {
        try {
          const res = await fetch('/latest');
          const data = await res.json();
          if (data.pot_value !== null) {
            document.getElementById('adc').textContent = data.pot_value;
            document.getElementById('volt').textContent = data.voltage.toFixed(3) + ' V';
          }
        } catch (e) {
          console.error(e);
        }
      }

      // cada  segundo
      setInterval(updateValues, 1000);
      updateValues();
    </script>
  </body>
</html>
"""

@app.route("/")
def index():
    return render_template_string(HTML_PAGE)

@app.route("/sensor_values", methods=["POST"])
def sensor_values():
    global latest_data
    data = request.get_json()
    if not data:
        return "Invalid JSON", 400

    # Guardamos los últimos valores
    latest_data["pot_value"] = data.get("pot_value")
    latest_data["voltage"]   = data.get("voltage")

    print("Recibido:", latest_data)  # consola
    return jsonify({"status": "ok", "received": latest_data})

@app.route("/latest", methods=["GET"])
def latest():
    return jsonify(latest_data)

if __name__ == "__main__":

    app.run(host="0.0.0.0", port=5000, debug=False, use_reloader=False) # http://localhost:5000/


