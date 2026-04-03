#!/bin/bash

echo "🚀 Starting game server..."

nohup ./game_server > game.log 2>&1 &

echo "✅ Game server started!"

