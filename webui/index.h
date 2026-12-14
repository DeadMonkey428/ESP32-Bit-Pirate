#pragma once

inline const char* index_html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 Bit Pirate</title>
  <link rel="stylesheet" href="/style.css">
  <link rel="icon" type="image/svg+xml" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'%3E%3Ctext x='50%25' y='50%25' text-anchor='middle' dominant-baseline='central' font-family='sans-serif' font-size='56' font-weight='900' fill='%2300ff00'%3EB%3C/text%3E%3C/svg%3E">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover, user-scalable=no, interactive-widget=resizes-content">
</head>
<body>

  <!-- Main Terminal Area -->
  <main>
    <!-- Live plotter (parses numbers from terminal output) -->
    <section id="plot" class="plot" hidden>
      <div class="plot-bar">
        <div class="plot-tabs" role="group" aria-label="Plot view">
          <button id="plot-tab-curves" type="button" aria-pressed="true">📈 Curves</button>
          <button id="plot-tab-logic" type="button" aria-pressed="false">⎍ Logic</button>
        </div>
      </div>
      <div id="logic-ctl" class="plot-poll" hidden>
        <label class="plot-lbl" for="logic-pin">GPIO</label>
        <input type="number" id="logic-pin" min="0" max="48" value="6" inputmode="numeric">
        <select id="logic-samples" title="Samples">
          <option value="256">256 samples</option>
          <option value="512">512 samples</option>
          <option value="1024" selected>1024 samples</option>
        </select>
        <select id="logic-delay" title="Delay between samples">
          <option value="0">max speed</option>
          <option value="10">10 µs</option>
          <option value="100" selected>100 µs</option>
          <option value="1000">1 ms</option>
          <option value="5000">5 ms</option>
        </select>
        <button id="logic-cap" type="button">● Capture</button>
        <button id="logic-live" type="button" aria-pressed="false">↻ Live</button>
        <span id="logic-stats" class="logic-stats"></span>
      </div>
      <div id="curves-bar" class="plot-bar">
        <div id="plot-series" class="plot-series"></div>
        <div class="plot-ctl">
          <select id="plot-win" title="Time window">
            <option value="10">10 s</option>
            <option value="60" selected>1 min</option>
            <option value="300">5 min</option>
            <option value="0">All</option>
          </select>
          <button id="plot-pause" type="button" title="Pause / resume">⏸ Pause</button>
          <button id="plot-csv" type="button" title="Download CSV">⬇ CSV</button>
          <button id="plot-clear" type="button" title="Clear data">✖ Clear</button>
        </div>
      </div>
      <div id="curves-poll" class="plot-poll">
        <input
          type="text"
          id="plot-cmd"
          placeholder="Auto-repeat a command, e.g. temp"
          autocapitalize="off"
          autocomplete="off"
          autocorrect="off"
          spellcheck="false">
        <select id="plot-every" title="Interval">
          <option value="1000">1 s</option>
          <option value="2000">2 s</option>
          <option value="5000" selected>5 s</option>
          <option value="10000">10 s</option>
          <option value="30000">30 s</option>
        </select>
        <button id="plot-run" type="button">▶ Start</button>
      </div>
      <div class="plot-area">
        <canvas id="plot-canvas"></canvas>
        <div id="plot-empty" class="plot-empty">No values yet. Run e.g. <b>analogic 1</b>, or auto-repeat <b>temp</b> in 1WIRE mode. Every "name: number" line in the output becomes a curve.</div>
      </div>
    </section>

    <!-- Output area -->
    <textarea id="output" readonly></textarea>

    <!-- Input area -->
    <div class="input-area">
      <div class="input-wrap">
        <input
          type="text"
          id="command"
          placeholder="Enter command"
          autocapitalize="off"
          autocomplete="off"
          autocorrect="off"
          spellcheck="false">
        <button id="plot-btn" type="button" title="Live plotter">📈 Plot</button>
        <button id="ai-btn" type="button" title="Open Pirate Assistant">✨ AI</button>
        <button id="files-btn" type="button" title="Manage files">📁 Files</button>
      </div>
      <div class="actions">
        <button id="send-btn" type="button">📨 Send</button>
      </div>
    </div>

    <div id="history" class="history-area"></div>
  </main>

  <!-- WebSocket Lost -->
  <div id="ws-lost-popup" class="popup" style="display: none;">
    <div class="popup-main">
      <span class="popup-text">Connection lost.</span>
      <a href="#" onclick="location.reload()">Refresh</a>
    </div>
    <div class="popup-hint">One terminal session only</div>
  </div>

  <!-- AI Panel -->
  <div id="ai-panel-overlay" class="ai-overlay" style="display:none;"></div>
  <aside id="ai-panel" class="ai-panel" style="display:none;">
    <div class="ai-panel-header">
      <div>
        <h2>🏴‍☠️ Pirate Assistant</h2>
      </div>
      <button class="ai-close" type="button" aria-label="Close" onclick="closeAiPanel()">×</button>
    </div>

    <div class="ai-block">
      <label class="ai-label" for="ai-prompt">What do you want to do?</label>
      <textarea
        id="ai-prompt"
        placeholder="Example: How can I read an AT24C EEPROM?"
        autocapitalize="off"
        autocomplete="off"
        autocorrect="off"
        spellcheck="false"></textarea>
    </div>

    <div class="ai-actions">
      <button id="ai-translate-btn" type="button">Translate</button>
      <button id="ai-settings-btn">
        API Key
        <span id="api-status-dot"></span>
      </button>
    </div>

    <div id="ai-results" class="ai-results">
      <div class="ai-empty">No suggestions yet.</div>
    </div>
  </aside>

  <!-- API key modal -->
  <div id="api-key-overlay" class="modal-overlay" style="display:none;"></div>
  <div id="api-key-modal" class="modal" style="display:none;">
    <div class="modal-header">
      <h2>Gemini API Key</h2>
      <button class="modal-close" type="button" aria-label="Close" onclick="closeApiKeyModal()">×</button>
    </div>

    <div class="modal-body">
      <p class="modal-text">
        Please provide your Gemini API key, it will be saved locally. See <a href="https://ai.google.dev/gemini-api/docs/quickstart" target="_blank">Gemini API Quickstart</a>.
      </p>

      <label class="ai-label" for="gemini-api-key">API Key</label>
      <input
        type="password"
        id="gemini-api-key"
        placeholder="Paste Gemini API key here"
        autocapitalize="off"
        autocomplete="off"
        autocorrect="off"
        spellcheck="false">

      <div class="modal-actions">
        <button id="save-api-key-btn" type="button">Save locally</button>
        <button id="clear-api-key-btn" type="button">Clear</button>
      </div>
    </div>
  </div>

  <!-- File Panel -->
  <div id="file-panel-overlay" class="fp-overlay" style="display:none;"></div>
  <div id="file-panel" class="fp" style="display:none;"
       ondragover="onDropOver(event)"
       ondragleave="onDropLeave(event)"
       ondrop="onDrop(event)">
    <div class="fp-header">
      <h2 id="fp-header-title">📁 LittleFS</h2>
      <button class="fp-close" type="button" aria-label="Close" onclick="closeFilePanel()">×</button>
    </div>

    <div id="dropzone" class="fp-drop"
         ondragover="onDropOver(event)"
         ondragleave="onDropLeave(event)"
         ondrop="onDrop(event)">
      <p>Drag & drop a file here, or</p>
      <label class="fp-upload-btn">
        <input id="file-input" type="file" onchange="onFileInput(event)" />
        Choose file
      </label>
    </div>

    <div class="fp-list-header">
      <span id="fp-space">Loading...</span>
    </div>
    <div id="file-list" class="fp-list"></div>
  </div>

  <script src="/scripts.js"></script>
</body>
</html>
)rawliteral";