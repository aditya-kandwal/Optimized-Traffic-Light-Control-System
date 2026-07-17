from flask import Flask, request, jsonify
import subprocess
import json

app = Flask(__name__)

# Default starting states
current_density = {"N": 15, "S": 10, "E": 30, "W": 5}
current_plan = {"N": 20, "S": 20, "E": 20, "W": 20}

@app.route('/')
def serve_dashboard():
    # Serves the frontend file directly
    with open('index.html', 'r') as f:
        return f.read()

@app.route('/api/density', methods=['POST'])
def update_density():
    global current_density, current_plan
    data = request.json
    current_density.update(data)

    try:
        # Call the compiled C++ optimizer binary
        result = subprocess.run(
            ['./optimizer', str(current_density['N']), str(current_density['S']),
             str(current_density['E']), str(current_density['W'])],
            capture_output=True, text=True, check=True
        )
        current_plan = json.loads(result.stdout)
    except Exception as e:
        print(f"C++ Optimization failed: {e}")
        return jsonify({"error": "Failed to compute optimization"}), 500

    return jsonify({"status": "success", "plan": current_plan})

@app.route('/api/signal-plan', methods=['GET'])
def get_plan():
    return jsonify(current_plan)

if __name__ == '__main__':
    # Run the server on port 5000
    app.run(debug=True, port=5000)