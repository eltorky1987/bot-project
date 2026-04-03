#!/data/data/com.termux/files/usr/bin/bash

# اقفل القديم الأول
pkill -f bot.py
pkill -f game_server

sleep 2

echo "🚀 Starting fresh services..."

python bot.py &
./game_server &

wait
