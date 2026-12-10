#include <WiFi.h>
const char* ssid     = "NodeTest";
const char* password = "Nwarehouse2020";
int relayPin = 26; // Relay IN pin-kaga GPIO 26
int ledPin   = 2;  // Built-in LED-kaga GPIO 2
WiFiServer server(80);
void setup() {
    Serial.begin(115200);
    pinMode(relayPin, OUTPUT);
    pinMode(ledPin, OUTPUT);
    digitalWrite(relayPin, HIGH); // Relay OFF (Active-LOW module)
    digitalWrite(ledPin, LOW);    // LED OFF (Active-HIGH)
    delay(10);
    Serial.println();
    Serial.print("Connecting to ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("WiFi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    server.begin();
}
void loop() {
    WiFiClient client = server.available();
    if (client) {
        Serial.println("New Client.");
        String currentLine = "";
        while (client.connected()) {
            if (client.available()) {
                char c = client.read();
                Serial.write(c);
                if (c == '\n') {
                    if (currentLine.length() == 0) {
                        client.println("HTTP/1.1 200 OK");
                        client.println("Content-type:text/html");
                        client.println();
                        // Phone browser-la perusa theriyura maari viewport & font size
                        client.print("<html><head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"></head>");
                        client.print("<body style=\"font-family:sans-serif; text-align:center; margin-top:30px;\">");
                        // Relay Controls
                        client.print("<h2>Relay Control</h2>");
                        client.print("<p><a href=\"/R_ON\"><button style=\"font-size:20px; padding:10px 25px; background:green; color:white;\">RELAY ON</button></a></p>");
                        client.print("<p><a href=\"/R_OFF\"><button style=\"font-size:20px; padding:10px 25px; background:red; color:white;\">RELAY OFF</button></a></p><hr>");

                        // LED Controls
                        client.print("<h2>LED Control</h2>");
                        client.print("<p><a href=\"/L_ON\"><button style=\"font-size:20px; padding:10px 25px; background:blue; color:white;\">LED ON</button></a></p>");
                        client.print("<p><a href=\"/L_OFF\"><button style=\"font-size:20px; padding:10px 25px; background:gray; color:white;\">LED OFF</button></a></p>");

                        client.print("</body></html>");
                        client.println();
                        break;
                    } else {
                        currentLine = "";
                    }
                } else if (c != '\r') {
                    currentLine += c;
                }

                // Relay Commands (Active-LOW)
                if (currentLine.endsWith("GET /R_ON")) {
                    digitalWrite(relayPin, LOW);
                }
                if (currentLine.endsWith("GET /R_OFF")) {
                    digitalWrite(relayPin, HIGH);
                }

                // LED Commands (Active-HIGH)
                if (currentLine.endsWith("GET /L_ON")) {
                    digitalWrite(ledPin, HIGH);
                }
                if (currentLine.endsWith("GET /L_OFF")) {
                    digitalWrite(ledPin, LOW);
                }
            }
        }
        client.stop();
        Serial.println("Client Disconnected.");
    }
}
