#!/usr/bin/env python
"""
Web Bridge for Stock Trading App - Windows Version
"""

import json
import subprocess
import os
import sys
from flask import Flask, request, jsonify
from flask_cors import CORS

app = Flask(__name__)
CORS(app, origins=["http://localhost:8000", "http://127.0.0.1:8000"])

# Path to your compiled C++ executable
CPP_EXECUTABLE = "StockTradingApp.exe"

@app.route('/')
def home():
    return jsonify({"message": "Stock Trading API is running!"})

@app.route('/api/test')
def test():
    return jsonify({"success": True, "message": "API is working!"})

def run_cpp_command(command, input_data=""):
    """Run C++ executable with given command and input"""
    try:
        process = subprocess.Popen(
            [CPP_EXECUTABLE],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            universal_newlines=True,
            shell=True
        )
        
        # Build the input sequence
        full_input = command + "\n" + input_data + "0\n"
        
        stdout, stderr = process.communicate(input=full_input)
        return stdout, stderr
    except Exception as e:
        return "", str(e)

def parse_user_output(output):
    """Parse C++ output to extract user data"""
    lines = output.strip().split('\n')
    user_data = {}
    
    for line in lines:
        if "Welcome" in line:
            parts = line.split('Welcome')[-1].strip().split('(')
            if len(parts) == 2:
                user_data['name'] = parts[0].strip()
                user_data['role'] = parts[1].replace(')', '').strip()
        elif "User ID:" in line:
            user_data['id'] = int(line.split('User ID:')[-1].strip())
        elif "Balance:" in line:
            balance_str = line.split('Balance:')[-1].strip().replace('$', '')
            user_data['balance'] = float(balance_str)
    
    return user_data

@app.route('/api/login', methods=['POST', 'OPTIONS'])
def login():
    """Handle user login"""
    if request.method == 'OPTIONS':
        return jsonify({"success": True})
        
    data = request.get_json()
    email = data.get('email', '')
    password = data.get('password', '')
    
    # For demo - return success with test user
    if email and password:
        return jsonify({
            'success': True,
            'user': {
                'id': 101,
                'name': 'Demo User',
                'email': email,
                'role': 'ADMIN' if 'admin' in email else 'USER',
                'balance': 10000.00
            }
        })
    else:
        return jsonify({
            'success': False,
            'message': 'Email and password required'
        })

@app.route('/api/register', methods=['POST', 'OPTIONS'])
def register():
    """Handle user registration"""
    if request.method == 'OPTIONS':
        return jsonify({"success": True})
        
    data = request.get_json()
    return jsonify({
        'success': True,
        'message': 'User registered successfully (demo mode)'
    })

@app.route('/api/stocks', methods=['GET'])
def get_stocks():
    """Get all available stocks"""
    try:
        # Demo stocks data
        stocks = [
            {'stock_id': 1, 'name': 'Apple Inc.', 'price': 150.25, 'quantity': 500},
            {'stock_id': 2, 'name': 'Tesla Inc.', 'price': 240.78, 'quantity': 300},
            {'stock_id': 3, 'name': 'Google Inc.', 'price': 120.45, 'quantity': 200},
            {'stock_id': 4, 'name': 'Microsoft Corp.', 'price': 315.02, 'quantity': 150}
        ]
        return jsonify({'success': True, 'stocks': stocks})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/portfolio/<user_id>', methods=['GET'])
def get_portfolio(user_id):
    """Get user portfolio"""
    try:
        portfolio = [
            {'stock_id': 1, 'name': 'Apple Inc.', 'quantity': 10, 'avg_price': 145.50, 'current_price': 150.25},
            {'stock_id': 2, 'name': 'Tesla Inc.', 'quantity': 5, 'avg_price': 250.30, 'current_price': 240.78}
        ]
        return jsonify({'success': True, 'portfolio': portfolio})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/transactions/<user_id>', methods=['GET'])
def get_transactions(user_id):
    """Get user transactions"""
    try:
        transactions = [
            {'trans_id': 1, 'user_id': int(user_id), 'stock_id': 1, 'quantity': 10, 'price': 145.50, 'type': 'BUY', 'datetime': '2023-11-04 09:00:00'},
            {'trans_id': 2, 'user_id': int(user_id), 'stock_id': 2, 'quantity': 5, 'price': 250.30, 'type': 'BUY', 'datetime': '2023-11-04 08:30:00'}
        ]
        return jsonify({'success': True, 'transactions': transactions})
    except Exception as e:
        return jsonify({'success': False, 'message': str(e)})

@app.route('/api/trade/<action>', methods=['POST', 'OPTIONS'])
def trade_stock(action):
    """Handle stock trading (buy/sell)"""
    if request.method == 'OPTIONS':
        return jsonify({"success": True})
        
    data = request.get_json()
    user_id = data.get('user_id')
    stock_id = data.get('stock_id')
    quantity = data.get('quantity')
    
    return jsonify({
        'success': True,
        'message': f'{action.upper()} order executed for {quantity} shares',
        'new_balance': 9500.00
    })

if __name__ == '__main__':
    print("Starting Stock Trading Web Bridge...")
    print("API: http://localhost:5000")
    print("Frontend: http://localhost:8000")
    print("Test API: http://localhost:5000/api/test")
    app.run(debug=True, port=5000, host='0.0.0.0')