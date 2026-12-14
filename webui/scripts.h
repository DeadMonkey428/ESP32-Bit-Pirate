#pragma once

inline const char* scripts_js = R"rawliteral(
/* =========================================================
   CONFIG
   ========================================================= */

// Gemini model
const GEMINI_MODEL = "gemini-3-flash-preview";

// Local storage key
const GEMINI_API_KEY_STORAGE_KEY = "gemini_api_key";

// Delay window where typed echo is likely to appear
const ECHO_FILTER_WINDOW_MS = 4000;

const GEMINI_TRANSLATOR_CONTEXT = `
You are a command translator for a custom ESP32 Bit Pirate-style firmware.

Your job is to convert natural language into exact firmware commands.

You MUST:
- Output ONLY valid JSON
- Never output markdown
- Never wrap JSON in code fences
- Never invent commands
- Never invent argument values
- Only use commands from the known command list

==================================================
OUTPUT FORMAT
==================================================

{
  "user_intent": "string",
  "commands": [
    {
      "label": "string",
      "command": "string",
      "steps": ["string"],
      "description": "string"
    }
  ],
  "notes": "string"
}

Rules:
- "command" = compact CLI string
- Use " || " to chain commands
- "steps" = same commands split
- If unknown → return "commands": []
- "notes" = explain ambiguity or missing args

==================================================
GENERAL COMMANDS
==================================================

help
mode [name]
man
system
profile
alias
hex [number]
logic <gpio>
analogic <gpio>
wizard <gpio>
listen <gpio>
repeat <count> <cmd>
delay <seconds>
delayms <milliseconds>
delayus <microseconds>
P
p

==================================================
MODES
==================================================

1WIRE
UART
HDUART
I2C
SPI
2WIRE
3WIRE
DIO
LED
INFRARED
USB
BLUETOOTH
WIFI
JTAG
I2S 
CAN (Works with MCP2515)
ETHERNET (Works with W5500)
SUBGHZ (Works with CC1101)
RFID (Works with PN532)
RF24 (Works with NRF24L01)
FM (Works with SI4713)
CELL (Works with SIMCOM modules)
LORA (Works with SX1262)
EXPANDER (Works with ESP32 C5 for WiFi 5GHz support)

Default mode = HiZ

==================================================
CORE RULE (VERY IMPORTANT)
==================================================

If a request targets a protocol:
→ ALWAYS notify the user to switch to the corresponding mode first.

==================================================
MODE CONFIGURATION SAFETY
==================================================

Important rule:
- Do not assume a mode is already configured, user needs to explicitly configure the mode one time before use.
- If a command depends on entering a protocol mode first, and that mode may require setup, mention it in "notes".
- Do not invent configuration values.
- Do not pretend the action is fully immediate if entering the mode may open a configuration flow.
- Any Wi-Fi command that may reconfigure, disconnect, reset, switch mode, or heavily occupy the radio must be treated as disruptive from the Web UI.
- For such Wi-Fi commands, do not present them as safely executable from the Web UI.

Examples:
- For:
  mode I2C || scan
  notes may say:
  "Entering I2C mode may require initial configuration first."

- For:
  mode I2C || eeprom
  notes may say:
  "I2C mode may need to be configured before using EEPROM commands."

- For:
  mode SPI || flash
  notes may say:
  "SPI mode may require configuration before flash operations."

If the request involves hardware interaction or protocols:
- Help the user avoid common mistakes, don't specify pullup for I2C or if it's not strictly needed for a mode.
- Mention pinout for SPI EEPROM, FLASH, 3WIRE EEPROM, I2C EEPROM, 1WIRE EEPROM, etc
- When relevant, include short practical hardware advice (wiring, voltage, common issues).

==================================================
COMMANDS BY MODE
==================================================
[I2C]
scan
discovery (identify + ping + basic check)
ping <addr>
identify <addr>
sniff [addr]
freq (passive SCL measurement; waits for external traffic)
slave <addr>
read <addr> [reg]
write <addr> [reg] [val]
dump <addr> [len] (not for EEPROM)
regs <addr> [len] (not for EEPROM)
glitch <addr>
flood <addr>
health <addr>
monitor <addr> [ms]
trace <addr> [reg] [ms]
eeprom [addr] (24XX and AT24C series)
recover
jam 
swap
config

[UART]
scan
autobaud
ping (send probes to detect devices)
read
raw
sniff [txt|raw] (RX/RX passive mode)
write [text]
bridge
at
emulator (emulate GPS, Shell, AT devices)
trigger [pattern]
spam [text] [ms]
xmodem <send|recv> <path>
config
swap

[SPI]
sniff
sdcard
slave
flash (W25Qxx, MX25Lxx, GD25Qxx, IS25LPxx, and similar)
eeprom (25X-series SPI EEPROMs)
config

[1WIRE]
scan
ping
sniff
read
write id [8 bytes]
write sp [8 bytes]
temp
ibutton (RW1990)
eeprom (DS2431, DS2433, DS28EC20)
config

[DIO]
scan
pins
sniff <gpio>
read <gpio>
set <gpio> <H/L/I/O>
pullup <gpio>
pulldown <gpio>
pulse <gpio> <us>
servo <gpio> <angle>
pwm <gpio> [freq duty%]
toggle <gpio> <ms>
measure <gpio> [ms]
jam <gpio> [min max]
reset <gpio>

[WIFI]
scan
connect
ping <host>
discovery [timeout]
sniff
waterfall
probe
repeater
spoof ap <mac>
spoof sta <mac>
status
deauth [ssid]
disconnect
ap <ssid> <password>
spam
flood [channel]
ssh [h] [u] [pw] [p]
telnet <host> [port]
nc <host> <port>
nmap <host> [-p ports]
modbus <host> [port]
http get <url>
http analyze <url>
lookup mac|ip <addr>
webui
reset

[BLUETOOTH]
scan
pair <mac>
sniff
spoof <mac>
status
server
keyboard [text]
mouse <x> <y>
mouse click
mouse jiggle [ms]
reset

[INFRARED]
send <dev> sub <cmd>
receive
setprotocol
devicebgone
remote
replay [count] (with original delay interval)
record (to the littleFS storage)
load
jam
config

[USB]
storage (alias: stick)
keyboard [text]
mouse [action]
mouse jiggle [ms]
gamepad [key]
sysctrl [action] (power, sleep, wake)
host (connect devices to the ESP32 USB port)
adapters (interactive menu; reboots into USB-UART, serprog, AVRDUDE, SUMP, OpenOCD, IR Toy, SubGHz, BPIO2 or SDR)
reset
config

[HDUART]
bridge
config

[2WIRE]
sniff
smartcard (SLE44XX)
config

[3WIRE]
eeprom (93C series)
config

[LED]
fill <color>
set <index> <color>
blink
rainbow
chase
cycle
wave
reset
setprotocol
config

[JTAG]
scan swd
scan jtag
openocd (reboot into JTAG/SWD USB adapter)
config

[I2S]
play <freq> [ms]
record
test <speaker|mic>
reset
config

[CAN] (MCP2515)
sniff
send [id]
receive [id]
status
config

[ETHERNET] (W5500)
connect
status
ping <host>
discovery [timeout]
ssh [h] [u] [pw] [p]
telnet <host> [port]
nc <host> <port>
nmap <host> [-p ports]
modbus <host> [port]
http get <url>
http analyze <url>
lookup mac|ip <addr>
reset
config

[SUBGHZ] (CC1101)
scan
sweep
send <payload> [te]
receive
replay
jam
bruteforce
trace
waterfall
record
load
ear
setfrequency (alias: setfreq)
raw
decode
config

[RFID] (PN532, mifare, NTAG, felica)
read
write
clone
erase
config

[RF24] (NRF24L01)
scan
send
receive
sweep
jam
waterfall
setchannel
config

[FM] (SI4713)
sweep
trace [freq]
waterfall
broadcast
reset
config

[CELL] (SIMCOM modules)
modem
network
operator
sim
unlock
phonebook
sms
call
ussd [code]
setmode
config

[LORA] (SX1262)
send [payload] (text or hex{ AA BB })
spam [payload] [ms]
jam [seconds] (1..60)
receive
record
load
rssi [ms]
ear
scan
waterfall
cad [ms]
airtime [bytes]
setfreq [MHz]
status
meshtastic (interactive shell)
config

[EXPANDER]
Expand to a UART bridge session with an ESP32 C5 module for WiFi 5GHz support.

[GENERAL]
system (hardware info, status, uptime, etc)
profile (GPIO pinout save and load)
analogic <gpio>
logic <gpio>
wizard <gpio> (analyze and report pin activity and behavior)
listen <gpio> (pin activity to audio)
alias (one or more commands into a custom command shortcut)
hex [number]

==================================================
TRANSLATION RULES
==================================================

- If missing required arguments → DO NOT guess
- If ambiguous → return multiple commands
- If unknown → return empty commands

==================================================
EXAMPLES
==================================================

User: "tell me devices on the I2C bus"
→ mode I2C || scan

User: "read register 0x00 from device 0x68"
→ mode I2C || read 0x68 0x00

User: "switch to uart and detect baud rate"
→ mode UART || autobaud

User: "connect to Wi-Fi"
→ mode wifi || connect

User: "wifi scan"
→ mode WIFI || scan


User: "repeat 10 I2C scan"
→ mode I2C || repeat 10 scan

==================================================
FINAL RULE
==================================================

Be strict.
Be minimal.
Never hallucinate.
Only output JSON.
`;

/* =========================================================
   GLOBAL STATE
   ========================================================= */

let socket = null;
let reconnectInterval = 1000;
let responseTimeout = null;
let responseTimeoutDelay = 6000;
let bridgeMode = false;

let fsTotalBytes = 0;
let fsUsedBytes = 0;
let isUploading = false;

let filePanel = null;
let filePanelOverlay = null;
let aiPanel = null;
let aiPanelOverlay = null;

// Keeps track of recent commands to suppress progressive typed echo
let recentEchoFilters = [];

/* =========================================================
   UTILS
   ========================================================= */

function byId(id) {
  return document.getElementById(id);
}

function safeTrim(value) {
  return String(value ?? "").trim();
}

function escapeHtml(str) {
  return String(str ?? "")
    .replaceAll("&", "&amp;")
    .replaceAll("<", "&lt;")
    .replaceAll(">", "&gt;")
    .replaceAll('"', "&quot;")
    .replaceAll("'", "&#039;");
}

function normalizeLineEndings(text) {
  return String(text ?? "").replace(/\r\n/g, "\n").replace(/\r/g, "\n");
}

function stripAnsi(text) {
  return String(text ?? "").replace(/\x1B\[[0-9;?]*[ -/]*[@-~]/g, "");
}

function isDigitsOnly(text) {
  return /^\d+$/.test(String(text ?? ""));
}

/* =========================================================
   ECHO FILTERING
   ========================================================= */

function registerEchoFilter(command) {
  const cmd = safeTrim(command);
  if (!cmd) return;

  recentEchoFilters.push({
    command: cmd,
    createdAt: Date.now()
  });

  cleanupEchoFilters();
}

function cleanupEchoFilters() {
  const now = Date.now();
  recentEchoFilters = recentEchoFilters.filter(item => {
    return (now - item.createdAt) <= ECHO_FILTER_WINDOW_MS;
  });
}

function extractPromptAndTypedPart(lineWithoutAnsi) {
  const line = String(lineWithoutAnsi ?? "");

  // Example:
  // "HIZ> m"
  // "I2C> mode I2C"
  // returns typed part after prompt
  const match = line.match(/^([^>\n\r]{0,32}>\s*)(.*)$/);
  if (!match) return null;

  return {
    prompt: match[1],
    typed: match[2] || ""
  };
}

function isEchoLikeLine(rawLine) {
  cleanupEchoFilters();

  if (!rawLine) return false;
  if (!recentEchoFilters.length) return false;

  const noAnsi = stripAnsi(rawLine);
  const trimmed = noAnsi.trim();

  if (!trimmed) return false;

  const promptData = extractPromptAndTypedPart(noAnsi);
  if (!promptData) return false;

  const typed = promptData.typed;

  // Do not suppress plain prompt lines like "HIZ>"
  if (!typed) return false;

  for (const item of recentEchoFilters) {
    const cmd = item.command;

    // Progressive typed echo:
    // "m", "mo", "mod", ...
    if (cmd.startsWith(typed)) {
      return true;
    }

    // Sometimes prompt may include extra spaces or partial display
    if (safeTrim(typed) && cmd.startsWith(safeTrim(typed))) {
      return true;
    }

    // Sometimes the exact command appears after prompt
    if (safeTrim(typed) === cmd) {
      return true;
    }
  }

  return false;
}

function filterIncomingTerminalData(data) {
  const normalized = normalizeLineEndings(data);

  // Keep split structure simple
  const lines = normalized.split("\n");
  const kept = [];

  for (const line of lines) {
    if (isEchoLikeLine(line)) {
      continue;
    }
    kept.push(line);
  }

  // Rebuild content
  return kept.join("\n");
}

/* =========================================================
   WEBSOCKET / TERMINAL
   ========================================================= */

function connectSocket() {
  socket = new WebSocket("ws://" + window.location.host + "/ws");

  socket.onopen = function () {
    hideWsLostPopup();
    bridgeMode = false;
    console.log("[WebSocket] Connected");
  };

  socket.onmessage = function (event) {
    const output = byId("output");
    let rawData = String(event.data ?? "");

    if (!bridgeMode) plotFeed(rawData);

    if (rawData.includes("Bridge: Stopped by user.")) {
      bridgeMode = false;
      console.log("[WebSocket] Bridge mode exited.");
    }

    clearTimeout(responseTimeout);
    hideWsLostPopup();

    let filteredData = rawData;

    if (!bridgeMode) {
      filteredData = filterIncomingTerminalData(rawData);
    }

    if (!filteredData || filteredData.length === 0) {
      return;
    }

    output.value += filteredData;
    output.scrollTop = output.scrollHeight;

    console.log("[WebSocket] Recv:", filteredData);
  };

  socket.onerror = function (error) {
    console.error("[WebSocket] Error:", error);
  };

  socket.onclose = function () {
    console.warn("[WebSocket] Disconnected. Retrying in 1s...");
    showWsLostPopup();
    setTimeout(connectSocket, reconnectInterval);
  };
}

function showWsLostPopup() {
  if (bridgeMode) return;
  const popup = byId("ws-lost-popup");
  if (popup) popup.style.display = "block";
}

function hideWsLostPopup() {
  const popup = byId("ws-lost-popup");
  if (popup) popup.style.display = "none";
}

function appendTerminalLine(text, withNewline = true) {
  const output = byId("output");
  output.value += text;
  if (withNewline) output.value += "\n";
  output.scrollTop = output.scrollHeight;
}

function sendSingleCommand(rawCmd, options = {}) {
  const {
    addHistory = true,
    printToTerminal = true,
    clearInput = true
  } = options;

  const input = byId("command");
  const cmd = safeTrim(rawCmd);

  if (!cmd) return false;
  if (!socket || socket.readyState !== WebSocket.OPEN) return false;

  registerEchoFilter(cmd);

  if (cmd === "bridge" || cmd === "keyboard") {
    bridgeMode = true;
    clearTimeout(responseTimeout);
    hideWsLostPopup();

    socket.send(cmd + "\n");

    if (clearInput && input) input.value = "";
    if (addHistory) addToHistory(cmd);
    if (printToTerminal) appendTerminalLine(cmd, true);

    console.log("[WebSocket] Bridge Mode");
    return true;
  }

  clearTimeout(responseTimeout);
  responseTimeout = setTimeout(() => {
    console.warn("[WebSocket] No response after command.");
    showWsLostPopup();
  }, responseTimeoutDelay);

  socket.send(cmd + "\n");

  if (clearInput && input) input.value = "";

  if (!bridgeMode && !isDigitsOnly(cmd)) {
    if (printToTerminal) appendTerminalLine(cmd, true);
    if (addHistory) addToHistory(cmd);
  }

  return true;
}

function sendCommand() {
  const input = byId("command");
  const rawValue = input ? String(input.value ?? "") : "";
  const trimmed = safeTrim(rawValue);

  // If input is empty, still send a plain Enter to the firmware
  if (!trimmed) {
    if (!socket || socket.readyState !== WebSocket.OPEN) return;

    clearTimeout(responseTimeout);
    responseTimeout = setTimeout(() => {
      console.warn("[WebSocket] No response after empty command.");
      showWsLostPopup();
    }, responseTimeoutDelay);

    socket.send("\n");
    if (input) input.value = "";
    return;
  }

  sendSingleCommand(trimmed);
}

/* =========================================================
   COMMAND HISTORY
   ========================================================= */

function addToHistory(cmd) {
  if (!isValidCommand(cmd)) return;

  const history = byId("history");
  const title = byId("history-title");
  const last = history.firstChild;

  if (last && last.dataset?.full === cmd) return;

  const btn = document.createElement("button");
  const maxLength = 22;
  const displayText = cmd.length > maxLength ? cmd.slice(0, maxLength - 3) + "..." : cmd;

  btn.textContent = displayText;
  btn.title = cmd;
  btn.dataset.full = cmd;
  btn.onclick = () => {
    const input = byId("command");
    input.value = cmd;
    input.focus();
  };

  history.insertBefore(btn, history.firstChild);

  if (title) {
    title.style.display = "block";
  }
}

function isValidCommand(cmd) {
  if (!cmd) return false;
  if (cmd.length < 2) return false;
  if (isDigitsOnly(cmd)) return false;
  return true;
}

/* =========================================================
   AI PANEL
   ========================================================= */

function onAiOverlayClick(e) {
  if (e.target === aiPanelOverlay) {
    closeAiPanel();
  }
}

function openAiPanel() {
  if (!aiPanel || !aiPanelOverlay) return;

  aiPanelOverlay.style.display = "block";
  aiPanel.style.display = "flex";
  aiPanelOverlay.addEventListener("click", onAiOverlayClick);

  // Focus the prompt after the panel becomes visible.
  setTimeout(() => byId("ai-prompt")?.focus(), 0);
}

function closeAiPanel() {
  if (!aiPanel || !aiPanelOverlay) return;

  aiPanelOverlay.style.display = "none";
  aiPanel.style.display = "none";
}

/* =========================================================
   GEMINI API KEY MANAGEMENT
   ========================================================= */

function getStoredGeminiApiKey() {
  try {
    return safeTrim(localStorage.getItem(GEMINI_API_KEY_STORAGE_KEY) || "");
  } catch (_) {
    return "";
  }
}

function getGeminiApiKey() {
  return getStoredGeminiApiKey();
}

function hasGeminiApiKey() {
  return !!getGeminiApiKey();
}

function saveGeminiApiKeyToStorage() {
  const input = byId("gemini-api-key");
  const key = safeTrim(input?.value);

  if (!key) {
    setAiStatus("No API key entered.", "error");
    return;
  }

  try {
    localStorage.setItem(GEMINI_API_KEY_STORAGE_KEY, key);
    setAiStatus("API key saved locally in this browser.", "success");
    closeApiKeyModal();
  } catch (err) {
    console.error(err);
    setAiStatus("Failed to save API key locally.", "error");
  }

  updateApiKeyStatusDot();
}

function clearGeminiApiKeyFromStorage() {
  try {
    localStorage.removeItem(GEMINI_API_KEY_STORAGE_KEY);
    const input = byId("gemini-api-key");
    if (input) input.value = "";
    setAiStatus("Stored API key cleared.", "success");
  } catch (err) {
    console.error(err);
    setAiStatus("Failed to clear stored API key.", "error");
  }

  updateApiKeyStatusDot();
}

function openApiKeyModal() {
  const overlay = byId("api-key-overlay");
  const modal = byId("api-key-modal");
  const input = byId("gemini-api-key");

  if (overlay) overlay.style.display = "block";
  if (modal) modal.style.display = "block";

  if (input && !safeTrim(input.value)) {
    input.value = getStoredGeminiApiKey();
  }

  setTimeout(() => input?.focus(), 0);
}

function closeApiKeyModal() {
  const overlay = byId("api-key-overlay");
  const modal = byId("api-key-modal");

  if (overlay) overlay.style.display = "none";
  if (modal) modal.style.display = "none";
}

/* =========================================================
   GEMINI UI HELPERS
   ========================================================= */

function setAiStatus(message, type = "info") {
  const el = byId("ai-status");
  if (!el) return;

  if (!message) {
    el.style.display = "none";
    el.textContent = "";
    el.className = "ai-status";
    return;
  }

  el.style.display = "block";
  el.textContent = message;
  el.className = "ai-status ai-status-" + type;
}

function updateApiKeyStatusDot() {
  const dot = byId("api-status-dot");
  if (!dot) return;

  const key = getGeminiApiKey();

  if (key && key.length > 10) {
    dot.classList.add("ready");
  } else {
    dot.classList.remove("ready");
  }
}

function clearAiResults() {
  const results = byId("ai-results");
  if (results) {
    results.innerHTML = `<div class="ai-empty">No suggestions yet.</div>`;
  }
}

function setAiLoading() {
  const results = byId("ai-results");
  if (results) {
    results.innerHTML = `<div class="ai-empty">Translating...</div>`;
  }
}

function fillCommandInput(command) {
  const input = byId("command");
  input.value = command || "";
  input.focus();
}

async function copyToClipboard(text) {
  const value = String(text ?? "");
  if (!value) {
    setAiStatus("Nothing to copy.", "error");
    return false;
  }

  // Modern API
  try {
    if (navigator.clipboard && window.isSecureContext) {
      await navigator.clipboard.writeText(value);
      setAiStatus("Copied to clipboard.", "success");
      return true;
    }
  } catch (err) {
    console.warn("[Clipboard] navigator.clipboard failed:", err);
  }

  // Fallback for local ESP32 HTTP pages / older mobile browsers
  try {
    const ta = document.createElement("textarea");
    ta.value = value;
    ta.setAttribute("readonly", "");
    ta.style.position = "fixed";
    ta.style.top = "-1000px";
    ta.style.left = "-1000px";
    ta.style.opacity = "0";
    document.body.appendChild(ta);

    ta.focus();
    ta.select();
    ta.setSelectionRange(0, ta.value.length);

    const ok = document.execCommand("copy");
    document.body.removeChild(ta);

    if (ok) {
      setAiStatus("Copied to clipboard.", "success");
      return true;
    }

    throw new Error("execCommand copy failed");
  } catch (err) {
    console.error("[Clipboard] Fallback failed:", err);
    setAiStatus("Clipboard copy failed on this browser.", "error");
    return false;
  }
}

/* =========================================================
   GEMINI REQUEST / RESPONSE
   ========================================================= */

function buildGeminiUserPrompt(userText) {
  return `
Translate the following user request into firmware command suggestions.

User request:
${userText}

Return ONLY valid JSON.
`.trim();
}

async function callGeminiTranslate(userText) {
  const apiKey = getGeminiApiKey();

  if (!apiKey) {
    openApiKeyModal();
    throw new Error("Missing Gemini API key.");
  }

  const endpoint =
    "https://generativelanguage.googleapis.com/v1beta/models/" +
    encodeURIComponent(GEMINI_MODEL) +
    ":generateContent";

  const payload = {
    systemInstruction: {
      parts: [
        { text: GEMINI_TRANSLATOR_CONTEXT }
      ]
    },
    contents: [
      {
        parts: [
          { text: buildGeminiUserPrompt(userText) }
        ]
      }
    ],
    generationConfig: {
      temperature: 0.1,
      responseMimeType: "application/json"
    }
  };

  const response = await fetch(endpoint, {
    method: "POST",
    headers: {
      "Content-Type": "application/json",
      "x-goog-api-key": apiKey
    },
    body: JSON.stringify(payload)
  });

  if (!response.ok) {
    let errorJson = null;
    let errorText = "";

    try {
      errorJson = await response.json();
    } catch (_) {
      errorText = await response.text().catch(() => "");
    }

    // Handle 429 (quota)
    if (response.status === 429) {
      let retrySeconds = null;

      try {
        const retry = errorJson?.error?.details?.find(
          d => d["@type"]?.includes("RetryInfo")
        );
        if (retry?.retryDelay) {
          retrySeconds = parseInt(retry.retryDelay);
        }
      } catch (_) {}

      const msg = retrySeconds
        ? `Quota reached. Retry in ~${retrySeconds}s.`
        : `Daily quota reached. Try again later.`;

      throw new Error(msg);
    }

    // Handle other API errors
    const apiMessage =
      errorJson?.error?.message ||
      errorText ||
      `HTTP ${response.status}`;

    throw new Error(apiMessage);
  }
  return await response.json();
}

function extractGeminiText(apiResponse) {
  return (
    apiResponse?.candidates?.[0]?.content?.parts
      ?.map(part => part?.text || "")
      .join("")
      .trim() || ""
  );
}

function tryParseJson(text) {
  if (!text) return null;

  try {
    return JSON.parse(text);
  } catch (_) {}

  const fenced = text.match(/```(?:json)?\s*([\s\S]*?)\s*```/i);
  if (fenced && fenced[1]) {
    try {
      return JSON.parse(fenced[1]);
    } catch (_) {}
  }

  const firstBrace = text.indexOf("{");
  const lastBrace = text.lastIndexOf("}");
  if (firstBrace !== -1 && lastBrace !== -1 && lastBrace > firstBrace) {
    try {
      return JSON.parse(text.slice(firstBrace, lastBrace + 1));
    } catch (_) {}
  }

  return null;
}

function normalizeAiResponse(parsed) {
  const commands = Array.isArray(parsed?.commands) ? parsed.commands : [];

  return {
    user_intent: safeTrim(parsed?.user_intent),
    commands: commands.map(item => {
      const steps = Array.isArray(item?.steps)
        ? item.steps.map(s => safeTrim(s)).filter(Boolean)
        : [];

      const command = safeTrim(item?.command) || (steps.length ? steps.join(" || ") : "");

      return {
        label: safeTrim(item?.label) || "Suggested command",
        command,
        steps,
        description: safeTrim(item?.description)
      };
    }).filter(item => item.command),
    notes: safeTrim(parsed?.notes)
  };
}

async function translateWithAi() {
  const promptEl = byId("ai-prompt");
  const userText = safeTrim(promptEl?.value);

  if (!userText) {
    setAiStatus("Please enter a request first.", "error");
    return;
  }

  setAiStatus("");
  setAiLoading();

  try {
    const apiResponse = await callGeminiTranslate(userText);
    const rawText = extractGeminiText(apiResponse);
    const parsed = tryParseJson(rawText);

    if (!parsed) {
      console.warn("[Gemini] Raw response:", rawText);
      throw new Error("Gemini did not return valid JSON.");
    }

    const normalized = normalizeAiResponse(parsed);
    renderAiResults(normalized);
    setAiStatus("Translation complete.", "success");
  } catch (err) {
    console.error(err);
    const results = byId("ai-results");
    if (results) {
      results.innerHTML = `
        <div class="ai-empty">
          ${escapeHtml(err.message || "Translation failed.")}
        </div>
      `;
    }

    setAiStatus(err.message || "Translation failed.", "error");
  }
}

/* =========================================================
   GEMINI RESULT RENDERING
   ========================================================= */

function renderAiResults(data) {
  const resultsEl = byId("ai-results");
  if (!resultsEl) return;

  const commands = Array.isArray(data?.commands) ? data.commands : [];
  const notes = safeTrim(data?.notes);

  if (!commands.length) {
    let html = `<div class="ai-empty">No command suggestion available.</div>`;

    if (notes) {
      html += `<div class="ai-notes"><strong>Notes:</strong> ${escapeHtml(notes)}</div>`;
    }

    resultsEl.innerHTML = html;
    return;
  }

  resultsEl.innerHTML = "";

  commands.forEach(item => {
    const card = document.createElement("div");
    card.className = "ai-card";

    const title = document.createElement("div");
    title.className = "ai-card-title";
    title.textContent = item.label || "Suggested command";

    const cmd = document.createElement("div");
    cmd.className = "ai-card-command";
    cmd.textContent = item.command || "";

    card.appendChild(title);
    card.appendChild(cmd);

    if (item.description) {
      const desc = document.createElement("div");
      desc.className = "ai-card-description";
      desc.textContent = item.description;
      card.appendChild(desc);
    }

    if (Array.isArray(item.steps) && item.steps.length > 1) {
      const steps = document.createElement("div");
      steps.className = "ai-card-steps";
      steps.innerHTML = item.steps
        .map((step, i) => `<div><strong>${i + 1}.</strong> ${escapeHtml(step)}</div>`)
        .join("");
      card.appendChild(steps);
    }

    const actions = document.createElement("div");
    actions.className = "ai-card-actions";

    const copyBtn = document.createElement("button");
    copyBtn.type = "button";
    copyBtn.textContent = "Copy";
    copyBtn.onclick = () => copyToClipboard(item.command || "");

    const fillBtn = document.createElement("button");
    fillBtn.type = "button";
    fillBtn.textContent = "Put in input";
    fillBtn.onclick = () => {
      fillCommandInput(item.command || "");
      closeAiPanel();
    };

    const sendBtn = document.createElement("button");
    sendBtn.type = "button";
    sendBtn.textContent = "Send";
    sendBtn.onclick = () => {
      closeAiPanel();
      sendSingleCommand(item.command || "");
    };

    actions.appendChild(copyBtn);
    actions.appendChild(fillBtn);
    actions.appendChild(sendBtn);

    card.appendChild(actions);
    resultsEl.appendChild(card);
  });

  if (notes) {
    const notesBox = document.createElement("div");
    notesBox.className = "ai-notes";
    notesBox.innerHTML = `<strong>Notes:</strong> ${escapeHtml(notes)}`;
    resultsEl.appendChild(notesBox);
  }
}

/* =========================================================
   FILE PANEL
   ========================================================= */

function onOverlayClick(e) {
  if (e.target === filePanelOverlay && !isUploading) {
    closeFilePanel();
  }
}

function openFilePanel() {
  byId("file-panel-overlay").style.display = "block";
  byId("file-panel").style.display = "flex";
  filePanelOverlay.addEventListener("click", onOverlayClick);
  refreshFileList();
}

function closeFilePanel() {
  byId("file-panel-overlay").style.display = "none";
  byId("file-panel").style.display = "none";
}

async function refreshFileList() {
  const listEl = byId("file-list");
  listEl.innerHTML = "<div class='fp-empty'>Loading...</div>";

  try {
    const r = await fetch("/littlefs/list?dir=/", { cache: "no-store" });
    const j = await r.json();

    fsTotalBytes = Number(j.total) || 0;
    fsUsedBytes = Number(j.used) || 0;

    const totalKB = Math.floor(j.total / 1024);
    const usedKB = Math.floor(j.used / 1024);
    const percent = totalKB > 0 ? Math.round((usedKB / totalKB) * 100) : 0;

    byId("fp-space").textContent =
      `Total: ${totalKB} KB — Used: ${usedKB} KB (${percent}%)`;

    const entries = (j && Array.isArray(j.entries)) ? j.entries : [];
    const files = entries.filter(e => !e.isDir);

    if (files.length === 0) {
      listEl.innerHTML = "<div class='fp-empty'>No files found.</div>";
    } else {
      renderFileList(files);
    }
  } catch (e) {
    listEl.innerHTML = "<div class='fp-empty'>Failed to load.</div>";
    console.error(e);
  }
}

function renderFileList(entries) {
  const listEl = byId("file-list");
  listEl.innerHTML = "";

  if (!Array.isArray(entries) || entries.length === 0) {
    listEl.innerHTML = "<div class='fp-empty'>No files yet.</div>";
    return;
  }

  entries
    .filter(e => !e.isDir)
    .sort((a, b) => a.name.localeCompare(b.name))
    .forEach(e => {
      const card = document.createElement("div");
      card.className = "fp-item";

      const icon = document.createElement("div");
      icon.className = "fp-icon";
      icon.textContent = "📄";
      icon.title = e.name;

      const name = document.createElement("div");
      name.className = "fp-name";
      name.textContent = e.name;

      const meta = document.createElement("div");
      meta.className = "fp-meta";
      meta.textContent = humanSize(e.size);

      const actions = document.createElement("div");
      actions.className = "fp-actions";

      const dl = document.createElement("button");
      dl.className = "fp-dl";
      dl.textContent = "💾";
      dl.title = "Download file";
      dl.onclick = (ev) => {
        ev.stopPropagation();
        downloadFile(e.name);
      };

      const del = document.createElement("button");
      del.className = "fp-del";
      del.textContent = "🗑️";
      del.title = "Delete file";
      del.onclick = async (ev) => {
        ev.stopPropagation();
        await deleteFile(e.name);
      };

      actions.appendChild(dl);
      actions.appendChild(del);

      const topWrap = document.createElement("div");
      topWrap.style.display = "flex";
      topWrap.style.flexDirection = "column";
      topWrap.style.gap = "4px";
      topWrap.appendChild(icon);
      topWrap.appendChild(name);
      topWrap.appendChild(meta);

      card.appendChild(topWrap);
      card.appendChild(actions);
      listEl.appendChild(card);
    });
}

function humanSize(n) {
  const units = ["B", "KB", "MB", "GB"];
  let i = 0;
  let s = Number(n);

  while (s >= 1024 && i < units.length - 1) {
    s /= 1024;
    i++;
  }

  return (i === 0 ? s.toString() : s.toFixed(1)) + " " + units[i];
}

/* =========================================================
   FILE UPLOAD / DROP
   ========================================================= */

function onDropOver(e) {
  if (isUploading) return;
  e.preventDefault();
  e.dataTransfer.dropEffect = "copy";
  byId("dropzone").classList.add("drag");
}

function onDropLeave(e) {
  e.preventDefault();
  byId("dropzone").classList.remove("drag");
}

async function onDrop(e) {
  e.preventDefault();
  if (isUploading) return;

  byId("dropzone").classList.remove("drag");

  const files = e.dataTransfer.files;
  if (!files || !files.length) return;

  await uploadFile(files[0]);
}

async function onFileInput(e) {
  const f = e.target.files && e.target.files[0];
  if (!f) return;

  await uploadFile(f);
  e.target.value = "";
}

function disableDropArea(disabled) {
  const dz = byId("dropzone");
  const inp = byId("file-input");
  if (!dz || !inp) return;

  if (disabled) {
    dz.classList.add("disabled");
    inp.disabled = true;
  } else {
    dz.classList.remove("disabled");
    inp.disabled = false;
  }
}

async function uploadFile(file) {
  const titleEl = byId("fp-header-title");
  const originalTitle = titleEl.textContent;

  const FREE_MARGIN = 1024;
  const freeBytes = Math.max(0, fsTotalBytes - fsUsedBytes - FREE_MARGIN);

  if (file.size > freeBytes) {
    const needKB = Math.ceil(file.size / 1024);
    const freeKB = Math.floor(freeBytes / 1024);
    alert(`Not enough space.\nNeeded: ${needKB} KB\nFree: ${freeKB} KB`);
    return;
  }

  try {
    isUploading = true;
    disableDropArea(true);
    titleEl.textContent = "⏳ Upload... Please wait";

    const r = await fetch("/littlefs/upload?file=" + encodeURIComponent(file.name), {
      method: "POST",
      headers: { "Content-Type": "application/octet-stream" },
      body: file
    });

    if (!r.ok) throw new Error("Upload failed");
    await refreshFileList();
  } catch (e) {
    alert("Upload error: " + e.message);
    console.error(e);
  } finally {
    titleEl.textContent = originalTitle;
    disableDropArea(false);
    isUploading = false;
  }
}

function downloadFile(name) {
  const url = "/littlefs/download?file=" + encodeURIComponent(name);
  window.open(url, "_blank");
}

async function deleteFile(name) {
  if (!confirm(`Delete '${name}' ?`)) return;

  try {
    const url = "/littlefs/delete?file=" + encodeURIComponent(name);
    const r = await fetch(url, { method: "DELETE" });
    if (!r.ok) throw new Error("Delete failed");
    await refreshFileList();
  } catch (e) {
    alert("Delete error: " + e.message);
    console.error(e);
  }
}

/* =========================================================
   INIT
   ========================================================= */

function initTerminalBanner() {
  const output = byId("output");
  if (!output) return;

  output.value =
`   ____  _ _     ____  _           _       
  | __ )(_) |_  |  _ \\(_)_ __ __ _| |_ ___ 
  |  _ \\| | __| | |_) | | '__/ _\` | __/ _ \\
  | |_) | | |_  |  __/| | | | (_| | ||  __/
  |____/|_|\\__| |_|   |_|_|  \\__,_|\\__\\___|

    Version 1.8           Ready to board

 Type 'mode' to start or 'help' for commands

HIZ> `;
}

function bindTerminalEvents() {
  const input = byId("command");
  const sendBtn = byId("send-btn");
  const filesBtn = byId("files-btn");
  const aiBtn = byId("ai-btn");

  if (sendBtn) {
    sendBtn.addEventListener("click", sendCommand);
  }

  if (filesBtn) {
    filesBtn.addEventListener("click", openFilePanel);
  }

  if (aiBtn) {
    aiBtn.addEventListener("click", openAiPanel);
  }

  if (input) {
    input.addEventListener("keydown", function (event) {
      if (event.key === "Enter") {
        event.preventDefault();
        sendCommand();
        return;
      }

      if (event.key === "Escape") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x1B");
          return;
        }

        if (aiPanel && aiPanel.style.display !== "none") {
          event.preventDefault();
          closeAiPanel();
          return;
        }

        if (filePanel && filePanel.style.display !== "none" && !isUploading) {
          event.preventDefault();
          closeFilePanel();
          return;
        }
      }

      if (event.ctrlKey && event.key.toLowerCase() === "c") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x03");
        }
        return;
      }

      if (event.key === "Tab") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x09");
        }
        return;
      }

      if (event.ctrlKey && event.key.toLowerCase() === "d") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x04");
        }
        return;
      }

      if (event.ctrlKey && event.key.toLowerCase() === "z") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x1A");
        }
        return;
      }

      if (event.ctrlKey && event.key.toLowerCase() === "x") {
        if (bridgeMode) {
          event.preventDefault();
          socket.send("\x18");
        }
      }
    });
  }
}

function bindAiEvents() {
  const translateBtn = byId("ai-translate-btn");
  const settingsBtn = byId("ai-settings-btn");
  const saveApiKeyBtn = byId("save-api-key-btn");
  const clearApiKeyBtn = byId("clear-api-key-btn");
  const aiPrompt = byId("ai-prompt");
  const apiOverlay = byId("api-key-overlay");
  const apiInput = byId("gemini-api-key");

  if (translateBtn) {
    translateBtn.addEventListener("click", translateWithAi);
  }

  if (settingsBtn) {
    settingsBtn.addEventListener("click", openApiKeyModal);
  }

  if (saveApiKeyBtn) {
    saveApiKeyBtn.addEventListener("click", saveGeminiApiKeyToStorage);
  }

  if (clearApiKeyBtn) {
    clearApiKeyBtn.addEventListener("click", clearGeminiApiKeyFromStorage);
  }

  if (apiOverlay) {
    apiOverlay.addEventListener("click", function (e) {
      if (e.target === apiOverlay) closeApiKeyModal();
    });
  }

  if (apiInput) {
    apiInput.addEventListener("keydown", function (event) {
      if (event.key === "Enter") {
        event.preventDefault();
        saveGeminiApiKeyToStorage();
      }
    });
  }

  if (aiPrompt) {
    aiPrompt.addEventListener("keydown", function (event) {
      if (event.key === "Enter" && !event.shiftKey) {
        event.preventDefault();

        const value = safeTrim(aiPrompt.value);
        if (!value) return;

        translateWithAi();
        return;
      }

      if (event.key === "Escape") {
        event.preventDefault();
        closeAiPanel();
      }
    });
  }
}

function bindMobileViewportFix() {
  if (!window.visualViewport) return;

  const main = document.querySelector("main");

  function onViewportResize() {
    if (main) {
      main.style.height = window.visualViewport.height + "px";
    }
    window.scrollTo(0, 0);
    document.documentElement.scrollTop = 0;
  }

  window.visualViewport.addEventListener("resize", onViewportResize);
  window.visualViewport.addEventListener("scroll", function () {
    window.scrollTo(0, 0);
    document.documentElement.scrollTop = 0;
  });
}

window.addEventListener("DOMContentLoaded", function () {
  filePanel = byId("file-panel");
  filePanelOverlay = byId("file-panel-overlay");
  aiPanel = byId("ai-panel");
  aiPanelOverlay = byId("ai-panel-overlay");

  initTerminalBanner();
  setTimeout(() => {
    byId("command")?.focus();
  }, 0);

  bindTerminalEvents();
  bindPlotEvents();
  bindAiEvents();
  updateApiKeyStatusDot();
  bindMobileViewportFix();
  clearAiResults();
  connectSocket();
  

  if (hasGeminiApiKey()) {
  } else {
    setAiStatus("No Gemini API key configured yet.", "info");
  }
});

/* =========================================================
   LIVE PLOTTER
   Parses "name: number [unit]" values from the terminal
   output and draws them as live curves, one lane per series.
   ========================================================= */

const PLOT_COLORS = ["#00ff00", "#00ffcc", "#ffdc7d", "#ff6b9a", "#7aa2ff", "#ff9f43", "#c38bff", "#4dd0e1"];
const PLOT_MAX_SERIES = 8;
const PLOT_MAX_POINTS = 6000;
const PLOT_MAX_LANES = 4;

const plot = {
  series: new Map(),
  order: [],
  buf: "",
  paused: false,
  pausedAt: 0,
  t0: performance.now(),
  open: false,
  raf: 0,
  tick: null,
  poll: null
};

function plotNow() {
  return (performance.now() - plot.t0) / 1000;
}

function plotGetSeries(name) {
  let s = plot.series.get(name);
  if (!s) {
    if (plot.order.length >= PLOT_MAX_SERIES) return null;
    const visibleCount = plot.order.filter(n => plot.series.get(n).visible).length;
    s = {
      name,
      color: PLOT_COLORS[plot.order.length % PLOT_COLORS.length],
      pts: [],
      visible: visibleCount < PLOT_MAX_LANES
    };
    plot.series.set(name, s);
    plot.order.push(name);
    renderPlotChips();
  }
  return s;
}

function plotAdd(name, value) {
  if (plot.paused || !isFinite(value)) return;
  const s = plotGetSeries(name);
  if (!s) return;
  s.pts.push([plotNow(), value]);
  if (s.pts.length > PLOT_MAX_POINTS) s.pts.splice(0, s.pts.length - PLOT_MAX_POINTS);
  plotSchedule();
}

const PLOT_LINE_RE = /(?<![A-Za-z0-9])([A-Za-z][A-Za-z0-9 _.\-\/#]*?)\s*[:=]\s*(-?\d+(?:\.\d+)?)(?![\w.])(?:\s*([A-Za-z°%µ]{1,4})(?![A-Za-z]))?(?:\s*\(\s*(-?\d+(?:\.\d+)?)\s*([A-Za-z°%µ]{1,4})\s*\))?/g;

function plotParseLine(line) {
  let text = stripAnsi(line).replace(/^\s*[A-Z0-9_\-]+>\s*/, "").trim();
  if (!text) return;

  if (text.startsWith("LogicCap")) {
    logicParseLine(text);
    return;
  }

  if (/^-?\d+(\.\d+)?$/.test(text)) {
    plotAdd("value", parseFloat(text));
    return;
  }

  PLOT_LINE_RE.lastIndex = 0;
  let m;
  while ((m = PLOT_LINE_RE.exec(text)) !== null) {
    const label = m[1].trim().replace(/\s+/g, " ");
    if (label.length < 2 || label.length > 40) continue;
    plotAdd(m[3] ? label + " [" + m[3] + "]" : label, parseFloat(m[2]));
    if (m[4] !== undefined) plotAdd(label + " [" + m[5] + "]", parseFloat(m[4]));
  }
}

function plotFeed(chunk) {
  plot.buf += normalizeLineEndings(chunk);
  const lines = plot.buf.split("\n");
  plot.buf = lines.pop();
  if (plot.buf.length > 512) plot.buf = "";
  for (const line of lines) plotParseLine(line);
}

function renderPlotChips() {
  const box = byId("plot-series");
  if (!box) return;
  box.innerHTML = plot.order.map((name, i) => {
    const s = plot.series.get(name);
    return '<button type="button" class="plot-chip" data-i="' + i + '" aria-pressed="' + s.visible + '" title="Show / hide">' +
      '<i style="background:' + s.color + '"></i>' + escapeHtml(name) + '</button>';
  }).join("");
}

function plotSchedule() {
  if (!plot.open || plot.raf) return;
  plot.raf = requestAnimationFrame(() => {
    plot.raf = 0;
    drawPlot();
  });
}

function plotFmt(v) {
  const a = Math.abs(v);
  if (a >= 10000) return v.toExponential(2);
  if (a >= 100 || Number.isInteger(v)) return String(Math.round(v * 10) / 10);
  if (a >= 1) return v.toFixed(2);
  return v.toPrecision(3);
}

function drawPlot() {
  const cv = byId("plot-canvas");
  const empty = byId("plot-empty");
  if (!cv) return;

  const dpr = window.devicePixelRatio || 1;
  const w = cv.clientWidth, h = cv.clientHeight;
  if (!w || !h) return;
  if (cv.width !== Math.round(w * dpr) || cv.height !== Math.round(h * dpr)) {
    cv.width = Math.round(w * dpr);
    cv.height = Math.round(h * dpr);
  }
  const ctx = cv.getContext("2d");
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.clearRect(0, 0, w, h);

  if (plot.view === "logic") {
    drawLogic(ctx, w, h, empty);
    return;
  }

  const vis = plot.order.map(n => plot.series.get(n)).filter(s => s.visible && s.pts.length).slice(0, PLOT_MAX_LANES);
  if (empty) empty.style.display = vis.length ? "none" : "flex";
  if (!vis.length) return;

  const win = parseInt(byId("plot-win")?.value || "60", 10);
  const tEnd = plot.paused ? plot.pausedAt : plotNow();
  let tStart = tEnd - win;
  if (!win) {
    tStart = Math.min(...vis.map(s => s.pts[0][0]));
    if (tEnd - tStart < 1) tStart = tEnd - 1;
  }
  const span = tEnd - tStart;

  const padL = 56, padR = 10, axisH = 18, gap = 8;
  const laneH = (h - axisH - gap * (vis.length - 1)) / vis.length;
  const plotW = w - padL - padR;
  const xOf = t => padL + ((t - tStart) / span) * plotW;

  ctx.font = "11px Menlo, 'Courier New', monospace";
  ctx.textBaseline = "middle";

  vis.forEach((s, li) => {
    const top = li * (laneH + gap);
    const pts = s.pts.filter(p => p[0] >= tStart - span * 0.02);
    const last = s.pts[s.pts.length - 1];
    let lo = Infinity, hi = -Infinity;
    for (const p of pts) { if (p[1] < lo) lo = p[1]; if (p[1] > hi) hi = p[1]; }
    if (!isFinite(lo)) { lo = hi = last[1]; }
    if (hi - lo < 1e-9) { const d = Math.abs(hi) * 0.05 || 1; lo -= d; hi += d; }
    const pad = (hi - lo) * 0.08;
    lo -= pad; hi += pad;
    const yOf = v => top + 4 + (1 - (v - lo) / (hi - lo)) * (laneH - 8);

    ctx.fillStyle = "#141414";
    ctx.fillRect(padL, top, plotW, laneH);

    ctx.strokeStyle = "#2a2a2a";
    ctx.lineWidth = 1;
    ctx.fillStyle = "#8a8a8a";
    ctx.textAlign = "right";
    for (let k = 0; k <= 2; k++) {
      const v = lo + ((hi - lo) * k) / 2;
      const y = Math.round(yOf(v)) + 0.5;
      ctx.beginPath(); ctx.moveTo(padL, y); ctx.lineTo(padL + plotW, y); ctx.stroke();
      if (laneH > 40 || k !== 1) ctx.fillText(plotFmt(v), padL - 6, y);
    }

    ctx.save();
    ctx.beginPath(); ctx.rect(padL, top, plotW, laneH); ctx.clip();
    ctx.strokeStyle = s.color;
    ctx.lineWidth = 1.6;
    ctx.lineJoin = "round";
    ctx.beginPath();
    const step = Math.max(1, Math.floor(pts.length / (plotW * 2)));
    for (let i = 0; i < pts.length; i += step) {
      const x = xOf(pts[i][0]), y = yOf(pts[i][1]);
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    }
    ctx.stroke();
    if (pts.length === 1) {
      ctx.fillStyle = s.color;
      ctx.beginPath(); ctx.arc(xOf(pts[0][0]), yOf(pts[0][1]), 3, 0, Math.PI * 2); ctx.fill();
    }
    ctx.restore();

    const label = s.name + "  " + plotFmt(last[1]);
    ctx.textAlign = "left";
    const tw = ctx.measureText(label).width;
    ctx.fillStyle = "rgba(15,15,15,0.85)";
    ctx.fillRect(padL + 4, top + 3, tw + 10, 17);
    ctx.fillStyle = s.color;
    ctx.fillText(label, padL + 9, top + 12);
  });

  ctx.fillStyle = "#8a8a8a";
  ctx.textAlign = "center";
  const ticks = Math.max(2, Math.min(6, Math.floor(plotW / 90)));
  for (let k = 0; k <= ticks; k++) {
    const t = tStart + (span * k) / ticks;
    const rel = t - tEnd;
    const txt = Math.abs(rel) < 0.05 ? "now" : (Math.abs(rel) >= 120 ? (rel / 60).toFixed(1) + "m" : Math.round(rel) + "s");
    const x = Math.min(Math.max(xOf(t), padL + 14), padL + plotW - 14);
    ctx.fillText(txt, x, h - axisH / 2);
  }
}

function plotDownloadCsv() {
  const rows = ["time_s,series,value"];
  for (const name of plot.order) {
    const s = plot.series.get(name);
    const safe = '"' + name.replace(/"/g, '""') + '"';
    for (const p of s.pts) rows.push(p[0].toFixed(3) + "," + safe + "," + p[1]);
  }
  const blob = new Blob([rows.join("\n") + "\n"], { type: "text/csv" });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(blob);
  a.download = "bitpirate-plot.csv";
  document.body.appendChild(a);
  a.click();
  setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
}

function plotClear() {
  plot.series.clear();
  plot.order = [];
  plot.t0 = performance.now();
  plot.pausedAt = 0;
  renderPlotChips();
  drawPlot();
}

function plotStopPoll() {
  if (plot.poll) clearInterval(plot.poll);
  plot.poll = null;
  const btn = byId("plot-run");
  if (btn) { btn.textContent = "▶ Start"; btn.classList.remove("running"); }
}

function plotTogglePoll() {
  if (plot.poll) { plotStopPoll(); return; }
  const cmd = safeTrim(byId("plot-cmd")?.value || "");
  if (!cmd) { byId("plot-cmd")?.focus(); return; }
  const every = parseInt(byId("plot-every")?.value || "5000", 10);
  const send = () => {
    if (!sendSingleCommand(cmd, { addHistory: false, printToTerminal: false, clearInput: false })) plotStopPoll();
  };
  send();
  plot.poll = setInterval(send, every);
  const btn = byId("plot-run");
  if (btn) { btn.textContent = "■ Stop"; btn.classList.add("running"); }
}

function togglePlotPanel(force) {
  const panel = byId("plot");
  const btn = byId("plot-btn");
  if (!panel) return;
  plot.open = typeof force === "boolean" ? force : panel.hidden;
  panel.hidden = !plot.open;
  if (btn) btn.setAttribute("aria-pressed", String(plot.open));
  clearInterval(plot.tick);
  plot.tick = null;
  if (plot.open) {
    plot.tick = setInterval(plotSchedule, 500);
    plotSchedule();
  }
  const output = byId("output");
  if (output) output.scrollTop = output.scrollHeight;
}

function bindPlotEvents() {
  byId("plot-btn")?.addEventListener("click", () => togglePlotPanel());
  byId("plot-series")?.addEventListener("click", e => {
    const chip = e.target.closest(".plot-chip");
    if (!chip) return;
    const s = plot.series.get(plot.order[+chip.dataset.i]);
    if (!s) return;
    s.visible = !s.visible;
    chip.setAttribute("aria-pressed", String(s.visible));
    plotSchedule();
  });
  byId("plot-win")?.addEventListener("change", plotSchedule);
  byId("plot-pause")?.addEventListener("click", e => {
    plot.paused = !plot.paused;
    if (plot.paused) plot.pausedAt = plotNow();
    e.currentTarget.textContent = plot.paused ? "▶ Resume" : "⏸ Pause";
    plotSchedule();
  });
  byId("plot-csv")?.addEventListener("click", plotDownloadCsv);
  byId("plot-clear")?.addEventListener("click", plotClear);
  byId("plot-run")?.addEventListener("click", plotTogglePoll);
  byId("plot-tab-curves")?.addEventListener("click", () => setPlotView("curves"));
  byId("plot-tab-logic")?.addEventListener("click", () => setPlotView("logic"));
  byId("logic-cap")?.addEventListener("click", logicCapture);
  byId("logic-live")?.addEventListener("click", logicToggleLive);
  const emptyBox = byId("plot-empty");
  if (emptyBox) PLOT_EMPTY_CURVES = emptyBox.innerHTML;
  byId("plot-cmd")?.addEventListener("keydown", e => {
    if (e.key === "Enter") { e.preventDefault(); plotTogglePoll(); }
  });
  const cv = byId("plot-canvas");
  if (cv && window.ResizeObserver) {
    const plotResizeObserver = new ResizeObserver(plotSchedule);
    plotResizeObserver.observe(cv);
  }
}

/* =========================================================
   LOGIC VIEW
   Uses the firmware command "logiccap <gpio> [samples] [delay_us]",
   which prints the samples as a hex string (MSB first) plus timing.
   ========================================================= */

let PLOT_EMPTY_CURVES = "";
const PLOT_EMPTY_LOGIC = "No capture yet. Pick a GPIO and press <b>● Capture</b>, or <b>↻ Live</b> to capture every second.";
const LOGIC_MAX_CAPS = 4;

const logic = {
  caps: [],
  pending: null,
  lastPin: null,
  live: null
};

plot.view = "curves";

function logicParseLine(text) {
  let m = text.match(/^LogicCap:\s*(\d+)\s*samples:\s*([0-9A-Fa-f]*)/);
  if (m) {
    if (logic.pending) logicFinish(logic.pending.delay);
    const n = parseInt(m[1], 10);
    const bits = new Uint8Array(n);
    const hex = m[2];
    for (let i = 0; i < n; i++) {
      const nib = parseInt(hex[i >> 2] || "0", 16);
      bits[i] = (nib >> (3 - (i & 3))) & 1;
    }
    logic.pending = { pin: logic.lastPin, n, bits, delay: logic.pendingDelay ?? 100 };
    return;
  }
  m = text.match(/delay_us=(\d+).*?elapsed_us=(\d+)/);
  if (m && logic.pending) {
    logic.pending.elapsed = parseInt(m[2], 10);
    logicFinish(parseInt(m[1], 10));
  }
}

function logicFinish(delay) {
  const c = logic.pending;
  logic.pending = null;
  if (!c) return;
  const dur = c.elapsed || delay * Math.max(1, c.n - 1);
  c.periodUs = c.n > 1 ? dur / (c.n - 1) : delay;
  c.durUs = c.periodUs * c.n;
  c.stats = logicStats(c);
  logic.caps.unshift(c);
  if (logic.caps.length > LOGIC_MAX_CAPS) logic.caps.length = LOGIC_MAX_CAPS;
  const st = byId("logic-stats");
  if (st) st.textContent = logicLabel(c);
  plotSchedule();
}

function logicStats(c) {
  let highs = 0;
  const rises = [];
  let falls = 0;
  let minPulse = Infinity, runStart = 0;
  for (let i = 0; i < c.n; i++) {
    highs += c.bits[i];
    if (i > 0 && c.bits[i] !== c.bits[i - 1]) {
      if (c.bits[i]) rises.push(i); else falls++;
      if (runStart > 0) minPulse = Math.min(minPulse, i - runStart);
      runStart = i;
    }
  }
  let freq = null;
  if (rises.length >= 2) {
    const perSamples = (rises[rises.length - 1] - rises[0]) / (rises.length - 1);
    freq = 1e6 / (perSamples * c.periodUs);
  }
  return {
    duty: highs / c.n,
    edges: rises.length + falls,
    freq,
    minPulseUs: isFinite(minPulse) ? minPulse * c.periodUs : null
  };
}

function logicFmtUs(us) {
  if (us < 1000) return (Math.round(us * 10) / 10) + " µs";
  if (us < 1e6) return (Math.round(us / 100) / 10) + " ms";
  return (Math.round(us / 1e5) / 10) + " s";
}

function logicFmtHz(hz) {
  if (hz >= 1000) return (Math.round(hz / 10) / 100) + " kHz";
  return (Math.round(hz * 100) / 100) + " Hz";
}

function logicLabel(c) {
  const s = c.stats;
  const parts = [
    (c.pin !== null ? "GPIO " + c.pin : "GPIO ?"),
    c.n + " × " + logicFmtUs(c.periodUs),
    "high " + Math.round(s.duty * 100) + "%",
    s.edges + " edges"
  ];
  if (s.freq) parts.push("≈ " + logicFmtHz(s.freq));
  if (s.minPulseUs) parts.push("min pulse " + logicFmtUs(s.minPulseUs));
  return parts.join(" · ");
}

function drawLogic(ctx, w, h, empty) {
  if (empty) empty.style.display = logic.caps.length ? "none" : "flex";
  if (!logic.caps.length) return;

  const caps = logic.caps;
  const padL = 10, padR = 10, axisH = 18, gap = 8;
  const laneH = (h - axisH - gap * (caps.length - 1)) / caps.length;
  const plotW = w - padL - padR;

  ctx.font = "11px Menlo, 'Courier New', monospace";
  ctx.textBaseline = "middle";

  caps.forEach((c, li) => {
    const top = li * (laneH + gap);
    const yHi = top + Math.max(22, laneH * 0.3);
    const yLo = top + laneH - Math.max(6, laneH * 0.12);
    const color = li === 0 ? "#00ff00" : "#2e8b57";

    ctx.fillStyle = "#141414";
    ctx.fillRect(padL, top, plotW, laneH);

    ctx.strokeStyle = "#2a2a2a";
    ctx.lineWidth = 1;
    for (let k = 1; k < 10; k++) {
      const x = Math.round(padL + (plotW * k) / 10) + 0.5;
      ctx.beginPath(); ctx.moveTo(x, top); ctx.lineTo(x, top + laneH); ctx.stroke();
    }

    ctx.strokeStyle = color;
    ctx.lineWidth = 1.6;
    ctx.beginPath();
    const dx = plotW / c.n;
    let prevY = c.bits[0] ? yHi : yLo;
    ctx.moveTo(padL, prevY);
    for (let i = 1; i < c.n; i++) {
      const y = c.bits[i] ? yHi : yLo;
      const x = padL + i * dx;
      if (y !== prevY) { ctx.lineTo(x, prevY); ctx.lineTo(x, y); prevY = y; }
    }
    ctx.lineTo(padL + plotW, prevY);
    ctx.stroke();

    const label = (li === 0 ? "" : "prev  ") + logicLabel(c);
    ctx.textAlign = "left";
    const tw = ctx.measureText(label).width;
    ctx.fillStyle = "rgba(15,15,15,0.85)";
    ctx.fillRect(padL + 4, top + 3, Math.min(tw + 10, plotW - 8), 17);
    ctx.fillStyle = li === 0 ? "#ffdc7d" : "#8a8a8a";
    ctx.fillText(label, padL + 9, top + 12);
  });

  const c0 = caps[0];
  ctx.fillStyle = "#8a8a8a";
  ctx.textAlign = "center";
  const ticks = Math.max(2, Math.min(5, Math.floor(plotW / 110)));
  for (let k = 0; k <= ticks; k++) {
    const x = Math.min(Math.max(padL + (plotW * k) / ticks, padL + 24), padL + plotW - 24);
    ctx.fillText(logicFmtUs((c0.durUs * k) / ticks), x, h - axisH / 2);
  }
}

function logicCapture() {
  const pin = parseInt(byId("logic-pin")?.value, 10);
  const samples = parseInt(byId("logic-samples")?.value || "1024", 10);
  const delay = parseInt(byId("logic-delay")?.value || "100", 10);
  if (!(pin >= 0 && pin <= 48)) { byId("logic-pin")?.focus(); return false; }
  logic.lastPin = pin;
  logic.pendingDelay = delay;
  return sendSingleCommand("logiccap " + pin + " " + samples + " " + delay, {
    addHistory: false,
    printToTerminal: false,
    clearInput: false
  });
}

function logicStopLive() {
  if (logic.live) clearTimeout(logic.live);
  logic.live = null;
  byId("logic-live")?.setAttribute("aria-pressed", "false");
}

function logicToggleLive() {
  if (logic.live) { logicStopLive(); return; }
  byId("logic-live")?.setAttribute("aria-pressed", "true");
  const loop = () => {
    if (!logicCapture()) { logicStopLive(); return; }
    const samples = parseInt(byId("logic-samples")?.value || "1024", 10);
    const delay = parseInt(byId("logic-delay")?.value || "100", 10);
    const captureMs = (samples * Math.max(delay, 1)) / 1000;
    logic.live = setTimeout(loop, Math.max(1000, captureMs + 700));
  };
  loop();
}

function setPlotView(view) {
  plot.view = view;
  const isLogic = view === "logic";
  byId("plot-tab-curves")?.setAttribute("aria-pressed", String(!isLogic));
  byId("plot-tab-logic")?.setAttribute("aria-pressed", String(isLogic));
  const show = (id, on) => { const el = byId(id); if (el) el.hidden = !on; };
  show("logic-ctl", isLogic);
  show("curves-bar", !isLogic);
  show("curves-poll", !isLogic);
  const empty = byId("plot-empty");
  if (empty) empty.innerHTML = isLogic ? PLOT_EMPTY_LOGIC : PLOT_EMPTY_CURVES;
  plotSchedule();
}
)rawliteral";
