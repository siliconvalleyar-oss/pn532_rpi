from flask import Flask, request, jsonify

app = Flask(__name__)

# Base de datos de prueba
users = {
    "1234abcd": {"balance": 100},
    "5678efgh": {"balance": 50}
}

@app.route("/pay", methods=["POST"])
def pay():
    data = request.get_json()
    uid = data.get("uid")
    amount = data.get("amount", 0)

    if uid not in users:
        return jsonify({"status": "error", "message": "Tarjeta no registrada"}), 400

    if users[uid]["balance"] >= amount:
        users[uid]["balance"] -= amount
        return jsonify({"status": "ok", "remaining": users[uid]["balance"]})
    else:
        return jsonify({"status": "error", "message": "Fondos insuficientes"}), 400

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
