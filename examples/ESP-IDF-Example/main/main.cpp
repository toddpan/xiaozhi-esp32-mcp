#include <Arduino.h>
#include <WebSocketMCP.h>

/* **************** Configuration Items **************** */
// WiFi settings
const char *WIFI_SSID = "your-ssid";
const char *WIFI_PASS = "your-password";

// WebSocket MCP server address
const char *MCP_ENDPOINT = "ws://your-mcp-server:port/path";

// LED control pin definition (for status indicators and tool control)
#define LED_PIN 2 /* ESP32 onboard LED */

/* ******************* Global variables **************** */
WebSocketMCP mcpClient;

/* ************** Connection status callback *********** */
void onConnectionStatus(bool connected) {
  if (connected) {
    Serial.println("[MCP] Connected to the server");
    // Register MCP tools after a successful connection
    mcpClient.registerTool(
        "led_control",
        "Control the ESP32 onboard LED",
        "{\"type\":\"object\",\"properties\":{\"state\":{\"type\":\"string\","
        "\"enum\":[\"on\",\"off\"]}},\"required\":[\"state\"]}",
        [](const String &argsJson) {
          MCP_JSON_DOC(doc, 256);
          if (deserializeJson(doc, argsJson)) {
            return WebSocketMCP::ToolResponse(true, "Invalid JSON arguments");
          }
          String state = doc["state"].as<String>();
          if (state == "on") {
            digitalWrite(LED_PIN, HIGH);
            return WebSocketMCP::ToolResponse(false, "LED is on");
          } else if (state == "off") {
            digitalWrite(LED_PIN, LOW);
            return WebSocketMCP::ToolResponse(false, "LED is off");
          }
          return WebSocketMCP::ToolResponse(
              true, "Invalid state, only 'on' or 'off' are allowed");
        });
    Serial.println("[MCP] LED control tool registered");
  } else {
    Serial.println("[MCP] Disconnected from the server");
  }
}

/* *********************** Setup *********************** */
void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("[WiFi] Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("[WiFi] Connected: " + WiFi.localIP().toString());

  // Initialize MCP client
  if (mcpClient.begin(MCP_ENDPOINT, onConnectionStatus)) {
    Serial.println("[MCP] Client initialization successful");
  } else {
    Serial.println("[MCP] Client initialization failed");
  }
}

/* *********************** Loop ************************ */
void loop() {
  // Handle MCP client events
  mcpClient.loop();
  delay(10);
}

/* ********** ESP-IDF entry point (Arduino style) ****** */
extern "C" void app_main() {
  initArduino();
  setup();
  for (;;) {
    loop();
  }
}
