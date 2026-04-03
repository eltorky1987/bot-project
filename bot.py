from flask import Flask, request, jsonify, render_template_string

app = Flask(__name__)

HTML_PAGE = """
<!DOCTYPE html>
<html lang="ar">
<head>
    <meta charset="UTF-8">
    <title>🤖 البوت الذكي</title>
</head>
<body style="font-family: Arial; text-align:center; background:#111; color:#0f0; padding:40px;">

    <h1>🤖 البوت شغال</h1>
    <p>اكتب رسالة وجرب</p>

    <input id="msg" placeholder="اكتب هنا" style="padding:10px; width:200px;">
    <button onclick="send()">إرسال</button>

    <p id="reply"></p>

    <script>
        function send() {
            fetch("/", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json"
                },
                body: JSON.stringify({
                    message: document.getElementById("msg").value
                })
            })
            .then(res => res.json())
            .then(data => {
                document.getElementById("reply").innerText = data.reply;
            });
        }
    </script>

</body>
</html>
"""

@app.route("/", methods=["GET"])
def home():
    return render_template_string(HTML_PAGE)

@app.route("/", methods=["POST"])
def bot():
    data = request.get_json() or {}
    msg = data.get("message", "").lower()

    # ردود ذكية بسيطة
    if "hello" in msg or "مرحبا" in msg:
        reply = "👋 أهلاً بيك!"
    elif "how are you" in msg:
        reply = "🤖 أنا بخير، شكراً!"
    elif "name" in msg:
        reply = "🤖 أنا بوت بسيط"
    else:
        reply = f"🤖 أنت قلت: {msg}"

    return jsonify({"reply": reply})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
