#ifndef WIFI_CONFIG_PORTAL_H
#define WIFI_CONFIG_PORTAL_H

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <DNSServer.h> 

#include <Preferences.h>  // Include the header
extern Preferences preference; 

class WiFiConfigPortal {
private:
 DNSServer dnsServer;
    const char* _apSSID = "ESP32_AP";
    const char* _apPassword = "12345678";
    WebServer _server{80};
    String _ssid;
    String _password;

    const String _htmlContent = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>WiFi Configuration</title>
  <style>
    :root {
      --bg-color: #f5f5f5;
      --text-color: #333;
      --card-bg: #fff;
      --border-color: #ddd;
      --primary-color: #4CAF50;
      --primary-hover: #45a049;
      --navbar-bg: #ffffff;
    }
    
    .dark-mode {
      --bg-color: #121212;
      --text-color: #f5f5f5;
      --card-bg: #1e1e1e;
      --border-color: #333;
      --primary-color: #2E7D32;
      --primary-hover: #1B5E20;
      --navbar-bg: #1a1a1a;
    }

    body {
      font-family: Arial, sans-serif;
      background-color: var(--bg-color);
      color: var(--text-color);
      margin: 0;
      padding: 0;
      transition: all 0.3s ease;
    }

    .navbar {
      background-color: var(--navbar-bg);
      padding: 15px 20px;
      box-shadow: 0 2px 5px rgba(0,0,0,0.1);
      position: relative;
    }

    .navbar-brand {
      color: var(--text-color);
      text-decoration: none;
      font-weight: bold;
      display: flex;
      align-items: center;
      gap: 12px;
      font-size: 1.1rem;
    }

    .dark-mode-toggle {
      position: absolute;
      top: 50%;
      right: 15px;
      transform: translateY(-50%);
      background: none;
      border: none;
      color: var(--text-color);
      cursor: pointer;
      padding: 8px;
      width: 40px;
      height: 40px;
      display: flex;
      align-items: center;
      justify-content: center;
      border-radius: 50%;
      transition: background-color 0.3s;
    }

    .dark-mode-toggle:hover {
      background-color: rgba(0,0,0,0.1);
    }

    .dark-mode .dark-mode-toggle:hover {
      background-color: rgba(255,255,255,0.1);
    }

    .mode-icon {
      width: 24px;
      height: 24px;
    }

    .sun-icon {
      display: none;
    }

    .dark-mode .moon-icon {
      display: none;
    }

    .dark-mode .sun-icon {
      display: block;
    }

    .container {
      max-width: 500px;
      margin: 30px auto;
      background: var(--card-bg);
      padding: 25px;
      border-radius: 10px;
      box-shadow: 0 2px 15px rgba(0,0,0,0.1);
    }

    h1 {
      text-align: center;
      color: var(--text-color);
      margin: 0 0 25px 0;
      font-size: 1.8rem;
    }

    .form-group {
      margin-bottom: 20px;
    }
    
    label {
      display: block;
      margin-bottom: 8px;
      font-weight: bold;
      color: var(--text-color);
      font-size: 0.95rem;
    }
    
    select, input {
      width: 100%;
      padding: 12px;
      border: 1px solid var(--border-color);
      border-radius: 6px;
      box-sizing: border-box;
      background-color: var(--card-bg);
      color: var(--text-color);
      font-size: 1rem;
    }
    
    button {
      background-color: var(--primary-color);
      color: white;
      border: none;
      padding: 14px;
      border-radius: 6px;
      cursor: pointer;
      width: 100%;
      font-size: 1rem;
      transition: background-color 0.3s;
      font-weight: bold;
    }
    
    button:hover {
      background-color: var(--primary-hover);
    }
    
    .status {
      margin-top: 25px;
      padding: 15px;
      border-radius: 6px;
      display: none;
      font-size: 0.95rem;
    }
    
    .success {
      background-color: #dff0d8;
      color: #3c763d;
      border: 1px solid #d0e9c6;
    }
    
    .error {
      background-color: #f2dede;
      color: #a94442;
      border: 1px solid #ebccd1;
    }
    
    .loading {
      text-align: center;
      margin: 25px 0;
      display: none;
      font-size: 1.1rem;
      color: var(--text-color);
    }
    
    .show-password {
      display: flex;
      align-items: center;
      gap: 10px;
      margin-top: 15px;
    }

    .show-password label {
      margin: 0;
      font-weight: normal;
      font-size: 0.95rem;
    }

    .show-password input[type="checkbox"] {
      margin: 0;
      width: auto;
      transform: scale(1.2);
    }
  </style>
</head>
<body>
  <nav class="navbar">
    <a class="navbar-brand" href="https://uilatech.com/" target="_blank">
      <svg class="mode-icon" xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <path d="M3 9l9-7 9 7v11a2 2 0 0 1-2 2H5a2 2 0 0 1-2-2z"></path>
        <polyline points="9 22 9 12 15 12 15 22"></polyline>
      </svg>
      Uilatech LLP, Belagavi
    </a>
    <button class="dark-mode-toggle" onclick="toggleDarkMode()">
      <svg class="mode-icon moon-icon" xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79z"></path>
      </svg>
      <svg class="mode-icon sun-icon" xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
        <circle cx="12" cy="12" r="5"></circle>
        <line x1="12" y1="1" x2="12" y2="3"></line>
        <line x1="12" y1="21" x2="12" y2="23"></line>
        <line x1="4.22" y1="4.22" x2="5.64" y2="5.64"></line>
        <line x1="18.36" y1="18.36" x2="19.78" y2="19.78"></line>
        <line x1="1" y1="12" x2="3" y2="12"></line>
        <line x1="21" y1="12" x2="23" y2="12"></line>
        <line x1="4.22" y1="19.78" x2="5.64" y2="18.36"></line>
        <line x1="18.36" y1="5.64" x2="19.78" y2="4.22"></line>
      </svg>
    </button>
  </nav>

  <div class="container">
    <h1>WiFi Configuration</h1>
    <form id="wifi-form">
      <div class="form-group">
        <label for="ssid">WiFi Network</label>
        <select id="ssid" name="ssid" required>
          <option value="">Select a network</option>
          %NETWORKS%
        </select>
      </div>
      <div class="form-group">
        <label for="password">Password</label>
        <input type="password" id="password" name="password" placeholder="Enter password">
      </div>
      <div class="show-password">
        <input type="checkbox" id="show-password" onchange="togglePassword()">
        <label for="show-password">Show Password</label>
      </div><br>
      <button type="submit">Connect</button>
    </form>
    <div id="loading" class="loading">
      <svg class="mode-icon" xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" style="animation: rotate 1s linear infinite;">
        <path d="M21 12a9 9 0 1 1-6.219-8.56"/>
      </svg>
      Connecting...
    </div>
    <div id="status-message" class="status"></div>
  </div>

  <script>
    function togglePassword() {
      const passwordField = document.getElementById('password');
      passwordField.type = passwordField.type === 'password' ? 'text' : 'password';
    }

    function toggleDarkMode() {
      document.body.classList.toggle('dark-mode');
    }

    document.getElementById('wifi-form').addEventListener('submit', function(e) {
      e.preventDefault();
      const form = e.target;
      const loading = document.getElementById('loading');
      const statusMsg = document.getElementById('status-message');
      
      loading.style.display = 'block';
      statusMsg.style.display = 'none';
      
      fetch('/save', {
        method: 'POST',
        body: new FormData(form)
      })
      .then(response => response.text())
      .then(text => {
        loading.style.display = 'none';
        statusMsg.style.display = 'block';
        statusMsg.textContent = text;
        statusMsg.className = 'status success';
      })
      .catch(error => {
        loading.style.display = 'none';
        statusMsg.style.display = 'block';
        statusMsg.textContent = 'Error: ' + error;
        statusMsg.className = 'status error';
      });
    });

    // Initialize dark mode based on system preference
    if (window.matchMedia('(prefers-color-scheme: dark)').matches) {
      document.body.classList.add('dark-mode');
    }

    // Add rotation animation for loading spinner
    const style = document.createElement('style');
    style.textContent = `
      @keyframes rotate {
        from { transform: rotate(0deg); }
        to { transform: rotate(360deg); }
      }
    `;
    document.head.appendChild(style);
  </script>
</body>
</html>
)rawliteral";

    String getNetworks() {
        String networks;

        /////This one line added below Shata
        WiFi.mode(WIFI_AP_STA);
        int n = WiFi.scanNetworks();
        for(int i=0; i<n; i++) {
            networks += "<option value='"+WiFi.SSID(i)+"'>"+WiFi.SSID(i)+" ("+WiFi.RSSI(i)+"dBm)</option>";
        }
        return networks;
    }

public:
    void begin() {

         WiFi.softAP(_apSSID, _apPassword);
    dnsServer.start(53, "*", WiFi.softAPIP());
        ////WiFi.softAP(_apSSID, _apPassword);
        _server.on("/", HTTP_GET, [this](){
            String html = _htmlContent;
            html.replace("%NETWORKS%", getNetworks());
            _server.send(200, "text/html", html);
        });

        _server.on("/save", HTTP_POST, [this](){
    if (_server.hasArg("ssid") && _server.hasArg("password")) {
        _ssid = _server.arg("ssid");
        _password = _server.arg("password");


        Serial.println("No stored credentials. Starting AP: " + String(_apSSID));
        
        // Save to Preferences
        preference.putString("SSID", _ssid);
        preference.putString("PASSWORD", _password);
        Serial.println("Credentials saved to Preferences!");
        
        // Restart to apply new settings
        _server.send(200, "text/plain", "Success! Rebooting...");
        delay(1000);
        ESP.restart();
    } else {
                _server.send(400, "text/plain", "Missing SSID or password");
            }
        });

        _server.begin();
    }

    void handleClient() {
        dnsServer.processNextRequest(); 
        _server.handleClient();
    }
};

#endif

