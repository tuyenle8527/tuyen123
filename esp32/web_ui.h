#ifndef WEB_UI_H
#define WEB_UI_H

#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="vi">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no" />
  <title>ESP32 RC Car Controller — Tay Cầm Điều Khiển Xe Ô Tô</title>
  <meta name="description" content="Giao diện Web tay cầm điều khiển xe ô tô chạy local trên ESP32 hỗ trợ cảm ứng giữ-để-chạy (touchstart/touchend) và điều chỉnh tốc độ xung PWM." />
  <style>
:root {
  /* Tactile Hardware Palette (HSL) - Matte Graphite, Aluminum & Safety Orange */
  --bg-chassis: hsl(220, 10%, 10%);
  --bg-panel: hsl(220, 10%, 14%);
  --bg-well: hsl(220, 12%, 8%);
  --bg-key: hsl(220, 9%, 19%);
  --bg-key-hover: hsl(220, 9%, 23%);
  --bg-key-active: hsl(220, 10%, 13%);

  --border-subtle: hsl(220, 8%, 22%);
  --border-strong: hsl(220, 8%, 28%);
  --bevel-highlight: hsla(0, 0%, 100%, 0.07);
  --bevel-shadow: hsla(0, 0%, 0%, 0.55);

  --text-primary: hsl(210, 15%, 94%);
  --text-secondary: hsl(215, 10%, 66%);
  --text-muted: hsl(215, 8%, 46%);

  --accent-amber: hsl(38, 92%, 54%);
  --accent-amber-soft: hsla(38, 92%, 54%, 0.16);
  --accent-green: hsl(152, 68%, 46%);
  --accent-green-soft: hsla(152, 68%, 46%, 0.16);
  --accent-stop: hsl(14, 86%, 52%);
  --accent-stop-hover: hsl(14, 88%, 57%);
  --accent-stop-active: hsl(14, 84%, 44%);

  --font-sans: 'Inter', -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif;
  --font-mono: 'JetBrains Mono', ui-monospace, SFMono-Regular, Menlo, Consolas, monospace;

  --radius-sm: 8px;
  --radius-md: 14px;
  --radius-lg: 20px;

  --shadow-panel: 0 14px 32px hsla(0, 0%, 0%, 0.45), inset 0 1px 0 var(--bevel-highlight);
  --shadow-key:
    0 5px 0 hsl(220, 12%, 7%),
    0 8px 16px hsla(0, 0%, 0%, 0.45),
    inset 0 1px 0 hsla(0, 0%, 100%, 0.1);
  --shadow-key-pressed:
    0 1px 0 hsl(220, 12%, 7%),
    0 2px 6px hsla(0, 0%, 0%, 0.4),
    inset 0 2px 5px hsla(0, 0%, 0%, 0.5);
  --shadow-stop:
    0 5px 0 hsl(14, 85%, 30%),
    0 8px 18px hsla(14, 86%, 20%, 0.45),
    inset 0 1px 0 hsla(0, 0%, 100%, 0.22);
  --shadow-stop-pressed:
    0 1px 0 hsl(14, 85%, 30%),
    inset 0 2px 6px hsla(0, 0%, 0%, 0.45);
}

*,
*::before,
*::after {
  box-sizing: border-box;
  margin: 0;
  padding: 0;
}

html,
body {
  height: 100%;
  background-color: var(--bg-chassis);
  color: var(--text-primary);
  font-family: var(--font-sans);
  -webkit-font-smoothing: antialiased;
  overscroll-behavior: none;
}

body {
  display: flex;
  flex-direction: column;
  min-height: 100dvh;
  padding: clamp(10px, 2vw, 20px);
  gap: clamp(10px, 1.8vw, 16px);
  max-width: 1120px;
  margin: 0 auto;
  width: 100%;
}

/* Prevent accidental mobile selection / callout during touch hold */
.no-select,
.ctrl-btn,
.stop-btn,
.preset-btn {
  user-select: none;
  -webkit-user-select: none;
  -webkit-touch-callout: none;
  touch-action: none;
}

/* Top Telemetry & Connection Header */
.topbar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: space-between;
  gap: 12px;
  background-color: var(--bg-panel);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 12px 16px;
  box-shadow: var(--shadow-panel);
}

.brand-group {
  display: flex;
  align-items: center;
  gap: 12px;
}

.status-led {
  width: 11px;
  height: 11px;
  border-radius: 50%;
  background-color: var(--accent-green);
  box-shadow: 0 0 0 3px var(--accent-green-soft);
  flex-shrink: 0;
  transition: background-color 0.15s ease, box-shadow 0.15s ease;
}

.status-led.is-moving {
  background-color: var(--accent-amber);
  box-shadow: 0 0 0 4px var(--accent-amber-soft);
}

.status-led.is-error {
  background-color: var(--accent-stop);
  box-shadow: 0 0 0 4px hsla(14, 86%, 52%, 0.2);
}

.brand-title {
  font-size: clamp(1rem, 1.8vw, 1.15rem);
  font-weight: 700;
  letter-spacing: -0.02em;
  line-height: 1.2;
}

.brand-subtitle {
  font-size: 0.76rem;
  color: var(--text-secondary);
  font-family: var(--font-mono);
}

.connection-bar {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 8px;
}

.mode-select,
.ip-input {
  background-color: var(--bg-well);
  color: var(--text-primary);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  padding: 7px 10px;
  font-size: 0.8rem;
  font-family: var(--font-mono);
  outline: none;
  transition: border-color 0.15s ease;
}

.mode-select:focus,
.ip-input:focus {
  border-color: var(--accent-amber);
}

.ip-input {
  width: 175px;
}

.ip-input[hidden] {
  display: none;
}

/* Main Controller Deck */
.controller-deck {
  flex: 1;
  display: grid;
  grid-template-columns: 1.05fr 0.95fr;
  gap: clamp(12px, 2vw, 20px);
  align-items: stretch;
}

.deck-panel {
  background-color: var(--bg-panel);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-lg);
  padding: clamp(16px, 2.4vw, 26px);
  box-shadow: var(--shadow-panel);
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  gap: 18px;
}

.panel-header {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 8px;
  border-bottom: 1px solid var(--border-subtle);
  padding-bottom: 10px;
}

.panel-label {
  font-size: 0.75rem;
  font-weight: 600;
  text-transform: uppercase;
  letter-spacing: 0.08em;
  color: var(--text-secondary);
}

.panel-hint {
  font-size: 0.74rem;
  font-family: var(--font-mono);
  color: var(--text-muted);
}

/* D-PAD Navigation Matrix */
.dpad-stage {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  padding: 6px 0;
}

.dpad-grid {
  display: grid;
  grid-template-columns: repeat(3, minmax(78px, 108px));
  grid-template-rows: repeat(3, minmax(78px, 102px));
  gap: clamp(10px, 1.6vw, 14px);
  background-color: var(--bg-well);
  padding: clamp(14px, 2vw, 20px);
  border-radius: 26px;
  border: 1px solid var(--border-subtle);
  box-shadow: inset 0 3px 10px hsla(0, 0%, 0%, 0.55);
}

.ctrl-btn {
  position: relative;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 5px;
  background-color: var(--bg-key);
  color: var(--text-primary);
  border: 1px solid var(--border-strong);
  border-radius: var(--radius-md);
  box-shadow: var(--shadow-key);
  cursor: pointer;
  transition:
    transform 0.06s ease,
    box-shadow 0.06s ease,
    background-color 0.1s ease,
    border-color 0.1s ease;
  -webkit-tap-highlight-color: transparent;
}

.ctrl-btn:hover {
  background-color: var(--bg-key-hover);
}

.ctrl-btn.is-pressed,
.ctrl-btn:active {
  transform: translateY(4px);
  background-color: var(--bg-key-active);
  border-color: var(--accent-amber);
  box-shadow: var(--shadow-key-pressed);
  color: var(--accent-amber);
}

.ctrl-btn svg {
  width: 26px;
  height: 26px;
  stroke-width: 2.3;
  pointer-events: none;
}

.btn-title {
  font-size: 0.82rem;
  font-weight: 700;
  letter-spacing: 0.02em;
  pointer-events: none;
}

.btn-keycap {
  font-size: 0.65rem;
  font-family: var(--font-mono);
  color: var(--text-muted);
  pointer-events: none;
}

.ctrl-btn.is-pressed .btn-keycap {
  color: var(--accent-amber);
}

/* Grid Placement */
.btn-forward {
  grid-column: 2;
  grid-row: 1;
}

.btn-left {
  grid-column: 1;
  grid-row: 2;
}

.btn-stop-center {
  grid-column: 2;
  grid-row: 2;
}

.btn-right {
  grid-column: 3;
  grid-row: 2;
}

.btn-backward {
  grid-column: 2;
  grid-row: 3;
}

/* Dedicated Tactile STOP Button */
.stop-btn {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 4px;
  background-color: var(--accent-stop);
  color: hsl(0, 0%, 100%);
  border: 1px solid hsl(14, 90%, 62%);
  border-radius: var(--radius-md);
  box-shadow: var(--shadow-stop);
  cursor: pointer;
  transition: transform 0.06s ease, box-shadow 0.06s ease, background-color 0.1s ease;
  -webkit-tap-highlight-color: transparent;
}

.stop-btn:hover {
  background-color: var(--accent-stop-hover);
}

.stop-btn.is-pressed,
.stop-btn:active {
  transform: translateY(4px);
  background-color: var(--accent-stop-active);
  box-shadow: var(--shadow-stop-pressed);
}

.stop-btn .btn-title {
  font-size: 0.84rem;
  font-weight: 800;
  letter-spacing: 0.05em;
}

.stop-btn .btn-keycap {
  color: hsla(0, 0%, 100%, 0.78);
}

.hold-status-strip {
  display: flex;
  align-items: center;
  justify-content: space-between;
  background-color: var(--bg-well);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  padding: 10px 14px;
  font-size: 0.8rem;
}

.hold-badge {
  font-family: var(--font-mono);
  font-weight: 600;
  padding: 3px 8px;
  border-radius: 5px;
  background-color: hsla(215, 10%, 50%, 0.15);
  color: var(--text-secondary);
}

.hold-badge.active {
  background-color: var(--accent-amber-soft);
  color: var(--accent-amber);
}

/* Right Panel: Telemetry + PWM Speed Control */
.telemetry-readout {
  display: grid;
  grid-template-columns: 1.15fr 0.85fr;
  gap: 12px;
}

.readout-box {
  background-color: var(--bg-well);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 14px 16px;
  display: flex;
  flex-direction: column;
  justify-content: space-between;
  gap: 6px;
}

.readout-caption {
  font-size: 0.7rem;
  font-family: var(--font-mono);
  text-transform: uppercase;
  letter-spacing: 0.06em;
  color: var(--text-muted);
}

.readout-value {
  font-family: var(--font-mono);
  font-size: clamp(1.15rem, 2.2vw, 1.45rem);
  font-weight: 700;
  letter-spacing: -0.02em;
  color: var(--text-primary);
}

.readout-value.state-moving {
  color: var(--accent-amber);
}

.readout-value.state-stopped {
  color: var(--accent-green);
}

.readout-sub {
  font-size: 0.75rem;
  font-family: var(--font-mono);
  color: var(--text-secondary);
}

/* Car Chassis & Wheel Telemetry Visualizer */
.chassis-card {
  background-color: var(--bg-well);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 12px 16px;
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 16px;
}

.wheel-col {
  display: flex;
  flex-direction: column;
  gap: 6px;
  font-family: var(--font-mono);
  font-size: 0.75rem;
}

.wheel-tag {
  color: var(--text-muted);
  font-size: 0.68rem;
}

.wheel-speed {
  font-weight: 700;
  color: var(--text-primary);
}

.car-svg-wrap {
  display: flex;
  align-items: center;
  justify-content: center;
}

.wheel-rect {
  fill: hsl(220, 10%, 24%);
  transition: fill 0.15s ease;
}

.wheel-rect.forward {
  fill: var(--accent-green);
}

.wheel-rect.backward {
  fill: var(--accent-amber);
}

/* PWM Slider Control Block */
.pwm-block {
  background-color: var(--bg-well);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 16px;
  display: flex;
  flex-direction: column;
  gap: 14px;
}

.pwm-top {
  display: flex;
  align-items: baseline;
  justify-content: space-between;
  gap: 8px;
}

.pwm-title {
  font-size: 0.86rem;
  font-weight: 600;
}

.pwm-numbers {
  font-family: var(--font-mono);
  font-size: 0.95rem;
  font-weight: 700;
  color: var(--accent-amber);
}

/* Custom Range Slider */
.pwm-slider-wrap {
  display: flex;
  flex-direction: column;
  gap: 8px;
}

.pwm-slider {
  -webkit-appearance: none;
  appearance: none;
  width: 100%;
  height: 14px;
  border-radius: 999px;
  background: linear-gradient(
    to right,
    var(--accent-amber) 0%,
    var(--accent-amber) var(--pwm-percent, 70%),
    hsl(220, 10%, 20%) var(--pwm-percent, 70%),
    hsl(220, 10%, 20%) 100%
  );
  border: 1px solid var(--border-strong);
  outline: none;
  cursor: pointer;
}

.pwm-slider::-webkit-slider-thumb {
  -webkit-appearance: none;
  appearance: none;
  width: 28px;
  height: 28px;
  border-radius: 8px;
  background-color: hsl(210, 15%, 92%);
  border: 2px solid hsl(220, 12%, 10%);
  box-shadow: 0 3px 8px hsla(0, 0%, 0%, 0.55);
  cursor: grab;
  transition: transform 0.1s ease;
}

.pwm-slider::-webkit-slider-thumb:active {
  cursor: grabbing;
  transform: scale(1.06);
  background-color: hsl(0, 0%, 100%);
}

.pwm-slider::-moz-range-thumb {
  width: 28px;
  height: 28px;
  border-radius: 8px;
  background-color: hsl(210, 15%, 92%);
  border: 2px solid hsl(220, 12%, 10%);
  box-shadow: 0 3px 8px hsla(0, 0%, 0%, 0.55);
  cursor: grab;
}

.pwm-ticks {
  display: flex;
  justify-content: space-between;
  font-family: var(--font-mono);
  font-size: 0.68rem;
  color: var(--text-muted);
}

.pwm-presets {
  display: grid;
  grid-template-columns: repeat(4, 1fr);
  gap: 8px;
}

.preset-btn {
  background-color: var(--bg-key);
  color: var(--text-secondary);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-sm);
  padding: 7px 6px;
  font-family: var(--font-mono);
  font-size: 0.74rem;
  font-weight: 600;
  cursor: pointer;
  transition: background-color 0.12s ease, color 0.12s ease, border-color 0.12s ease;
}

.preset-btn:hover {
  background-color: var(--bg-key-hover);
  color: var(--text-primary);
}

.preset-btn.is-active {
  background-color: var(--accent-amber-soft);
  color: var(--accent-amber);
  border-color: var(--accent-amber);
}

/* Emergency Brake Bar */
.emergency-stop-wide {
  padding: 13px 18px;
  flex-direction: row;
  gap: 10px;
  width: 100%;
}

/* Command Log Footer */
.log-bar {
  background-color: var(--bg-panel);
  border: 1px solid var(--border-subtle);
  border-radius: var(--radius-md);
  padding: 10px 16px;
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  font-family: var(--font-mono);
  font-size: 0.76rem;
}

.log-latest {
  display: flex;
  align-items: center;
  gap: 8px;
  color: var(--text-secondary);
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.log-tag {
  color: var(--accent-amber);
  font-weight: 600;
}

.log-meta {
  color: var(--text-muted);
}

/* Responsive Mobile Portrait & Compact Landscape */
@media (max-width: 820px) {
  .controller-deck {
    grid-template-columns: 1fr;
  }

  .dpad-grid {
    grid-template-columns: repeat(3, minmax(74px, 96px));
    grid-template-rows: repeat(3, minmax(72px, 88px));
  }
}

@media (max-height: 520px) and (orientation: landscape) {
  body {
    padding: 8px 12px;
    gap: 8px;
  }

  .topbar {
    padding: 8px 12px;
  }

  .controller-deck {
    grid-template-columns: 1fr 1fr;
  }

  .deck-panel {
    padding: 12px;
    gap: 10px;
  }

  .dpad-grid {
    grid-template-columns: repeat(3, 72px);
    grid-template-rows: repeat(3, 64px);
    gap: 8px;
    padding: 10px;
  }
}

</style>
</head>
<body class="no-select">
  <!-- Thanh trạng thái & cấu hình kết nối -->
  <header class="topbar" id="controller-header">
    <div class="brand-group">
      <span class="status-led" id="status-led" aria-hidden="true"></span>
      <div>
        <h1 class="brand-title">Tay Cầm Điều Khiển Xe ESP32</h1>
        <p class="brand-subtitle" id="endpoint-subtitle">Chế độ: Localhost ESP32 Simulator</p>
      </div>
    </div>

    <div class="connection-bar">
      <label for="connection-mode" class="panel-label">Kết nối:</label>
      <select id="connection-mode" class="mode-select" aria-label="Chế độ kết nối ESP32">
        <option value="local" selected>Localhost (Giả lập / Cùng Server)</option>
        <option value="esp32">ESP32 IP Trực tiếp (Wi-Fi)</option>
      </select>
      <input
        type="text"
        id="esp32-ip-input"
        class="ip-input"
        value="http://192.168.4.1"
        placeholder="http://192.168.4.1"
        aria-label="Địa chỉ IP của ESP32"
        hidden
      />
    </div>
  </header>

  <!-- Bảng điều khiển chính -->
  <main class="controller-deck" id="controller-main">
    <!-- Cột Trái: Cụm nút điều hướng D-Pad (Giữ là chạy, nhả là dừng) -->
    <section class="deck-panel" aria-labelledby="dpad-section-title">
      <div class="panel-header">
        <span class="panel-label" id="dpad-section-title">Điều hướng chuyển động</span>
        <span class="panel-hint">touchstart: Chạy • touchend: Dừng</span>
      </div>

      <div class="dpad-stage">
        <div class="dpad-grid" role="group" aria-label="Cụm phím điều hướng xe">
          <!-- Nút TIẾN -->
          <button
            type="button"
            id="btn-forward"
            class="ctrl-btn btn-forward"
            data-dir="FORWARD"
            data-code="F"
            aria-label="Tiến lên"
          >
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round">
              <path d="M12 19V5" />
              <path d="M5 12l7-7 7 7" />
            </svg>
            <span class="btn-title">TIẾN</span>
            <span class="btn-keycap">W / ↑</span>
          </button>

          <!-- Nút TRÁI -->
          <button
            type="button"
            id="btn-left"
            class="ctrl-btn btn-left"
            data-dir="LEFT"
            data-code="L"
            aria-label="Rẽ trái"
          >
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round">
              <path d="M19 12H5" />
              <path d="M12 19l-7-7 7-7" />
            </svg>
            <span class="btn-title">TRÁI</span>
            <span class="btn-keycap">A / ←</span>
          </button>

          <!-- Nút DỪNG Trung Tâm -->
          <button
            type="button"
            id="btn-stop-center"
            class="stop-btn btn-stop-center"
            data-dir="STOP"
            data-code="S"
            aria-label="Dừng xe"
          >
            <svg width="24" height="24" viewBox="0 0 24 24" fill="currentColor">
              <rect x="6" y="6" width="12" height="12" rx="2" />
            </svg>
            <span class="btn-title">DỪNG</span>
            <span class="btn-keycap">SPACE</span>
          </button>

          <!-- Nút PHẢI -->
          <button
            type="button"
            id="btn-right"
            class="ctrl-btn btn-right"
            data-dir="RIGHT"
            data-code="R"
            aria-label="Rẽ phải"
          >
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round">
              <path d="M5 12h14" />
              <path d="M12 5l7 7-7 7" />
            </svg>
            <span class="btn-title">PHẢI</span>
            <span class="btn-keycap">D / →</span>
          </button>

          <!-- Nút LÙI -->
          <button
            type="button"
            id="btn-backward"
            class="ctrl-btn btn-backward"
            data-dir="BACKWARD"
            data-code="B"
            aria-label="Lùi lại"
          >
            <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-linecap="round" stroke-linejoin="round">
              <path d="M12 5v14" />
              <path d="M19 12l-7 7-7-7" />
            </svg>
            <span class="btn-title">LÙI</span>
            <span class="btn-keycap">S / ↓</span>
          </button>
        </div>
      </div>

      <div class="hold-status-strip">
        <span>Cơ chế cảm ứng: <strong>Giữ là chạy, nhả là dừng</strong></span>
        <span class="hold-badge" id="input-source-badge">CHỜ LỆNH</span>
      </div>
    </section>

    <!-- Cột Phải: Trạng thái động cơ & Thanh trượt tốc độ PWM -->
    <section class="deck-panel" aria-labelledby="pwm-section-title">
      <div class="panel-header">
        <span class="panel-label" id="pwm-section-title">Điều tốc xung PWM & Động cơ</span>
        <span class="panel-hint">8-bit Timer (0 – 255)</span>
      </div>

      <!-- Thông số trạng thái trực tiếp -->
      <div class="telemetry-readout">
        <div class="readout-box">
          <span class="readout-caption">Trạng thái xe</span>
          <span class="readout-value state-stopped" id="state-display">ĐANG DỪNG</span>
          <span class="readout-sub" id="command-code-display">Lệnh: STOP (S)</span>
        </div>

        <div class="readout-box">
          <span class="readout-caption">Chu kỳ xung PWM</span>
          <span class="readout-value" id="pwm-duty-display">180 / 255</span>
          <span class="readout-sub" id="pwm-percent-display">Công suất: 71%</span>
        </div>
      </div>

      <!-- Sơ đồ 2 kênh động cơ Trái / Phải (L298N / TB6612) -->
      <div class="chassis-card" aria-label="Mô phỏng trạng thái bánh xe trái và phải">
        <div class="wheel-col">
          <span class="wheel-tag">KÊNH TRÁI (ENA)</span>
          <span class="wheel-speed" id="left-motor-readout">0 PWM • DỪNG</span>
        </div>

        <div class="car-svg-wrap" aria-hidden="true">
          <svg width="86" height="62" viewBox="0 0 86 62" fill="none">
            <!-- Bánh trái -->
            <rect id="wheel-fl" class="wheel-rect" x="8" y="6" width="12" height="18" rx="3" />
            <rect id="wheel-rl" class="wheel-rect" x="8" y="38" width="12" height="18" rx="3" />
            <!-- Khung xe -->
            <rect x="23" y="5" width="40" height="52" rx="9" fill="hsl(220, 10%, 17%)" stroke="hsl(220, 8%, 30%)" stroke-width="1.5" />
            <path d="M35 16L43 9L51 16" stroke="hsl(38, 92%, 54%)" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" />
            <!-- Bánh phải -->
            <rect id="wheel-fr" class="wheel-rect" x="66" y="6" width="12" height="18" rx="3" />
            <rect id="wheel-rr" class="wheel-rect" x="66" y="38" width="12" height="18" rx="3" />
          </svg>
        </div>

        <div class="wheel-col" style="text-align: right;">
          <span class="wheel-tag">KÊNH PHẢI (ENB)</span>
          <span class="wheel-speed" id="right-motor-readout">0 PWM • DỪNG</span>
        </div>
      </div>

      <!-- Thanh trượt (Slider) chỉnh tốc độ PWM -->
      <div class="pwm-block">
        <div class="pwm-top">
          <label for="pwm-slider" class="pwm-title">Thanh trượt tốc độ PWM</label>
          <span class="pwm-numbers" id="pwm-slider-label">180 PWM (71%)</span>
        </div>

        <div class="pwm-slider-wrap">
          <input
            type="range"
            id="pwm-slider"
            class="pwm-slider"
            min="0"
            max="255"
            step="1"
            value="180"
          />
          <div class="pwm-ticks">
            <span>0 (0%)</span>
            <span>64 (25%)</span>
            <span>128 (50%)</span>
            <span>191 (75%)</span>
            <span>255 (100%)</span>
          </div>
        </div>

        <div class="pwm-presets" role="group" aria-label="Mức tốc độ PWM đặt sẵn">
          <button type="button" class="preset-btn" id="preset-slow" data-pwm="100">Chậm (100)</button>
          <button type="button" class="preset-btn" id="preset-normal" data-pwm="150">Vừa (150)</button>
          <button type="button" class="preset-btn is-active" id="preset-fast" data-pwm="180">Nhanh (180)</button>
          <button type="button" class="preset-btn" id="preset-max" data-pwm="255">Tối đa (255)</button>
        </div>
      </div>

      <!-- Nút phanh khẩn cấp cỡ lớn -->
      <button
        type="button"
        id="btn-emergency-stop"
        class="stop-btn emergency-stop-wide"
        data-dir="STOP"
        data-code="S"
      >
        <svg width="18" height="18" viewBox="0 0 24 24" fill="currentColor">
          <rect x="5" y="5" width="14" height="14" rx="2" />
        </svg>
        <span class="btn-title">PHANH KHẨN CẤP (DỪNG NGAY)</span>
      </button>
    </section>
  </main>

  <!-- Nhật ký gói tin HTTP gửi xuống ESP32 -->
  <footer class="log-bar" id="telemetry-footer">
    <div class="log-latest">
      <span class="log-tag">[ESP32 TX]</span>
      <span id="last-request-log">Sẵn sàng — Chưa có lệnh điều khiển</span>
    </div>
    <div class="log-meta" id="latency-readout">Phản hồi: -- ms</div>
  </footer>

  <script>
/**
 * ESP32 RC Car Web Gamepad Logic (Chạy local trên localhost / ESP32 WebServer)
 * - Nút điều hướng: Tiến (F), Lùi (B), Trái (L), Phải (R), Dừng (S)
 * - Thanh trượt PWM: 0 - 255 (8-bit LEDC PWM trên ESP32)
 * - Sự kiện cảm ứng: touchstart (giữ là chạy) / touchend & touchcancel (nhả là dừng)
 */

(() => {
  const DIRECTION_META = {
    FORWARD: { code: 'F', label: 'ĐANG TIẾN', leftFactor: 1, rightFactor: 1 },
    BACKWARD: { code: 'B', label: 'ĐANG LÙI', leftFactor: -1, rightFactor: -1 },
    LEFT: { code: 'L', label: 'RẼ TRÁI', leftFactor: -0.65, rightFactor: 1 },
    RIGHT: { code: 'R', label: 'RẼ PHẢI', leftFactor: 1, rightFactor: -0.65 },
    STOP: { code: 'S', label: 'ĐANG DỪNG', leftFactor: 0, rightFactor: 0 },
  };

  const KEY_BINDINGS = {
    ArrowUp: 'FORWARD',
    KeyW: 'FORWARD',
    ArrowDown: 'BACKWARD',
    KeyS: 'BACKWARD',
    ArrowLeft: 'LEFT',
    KeyA: 'LEFT',
    ArrowRight: 'RIGHT',
    KeyD: 'RIGHT',
    Space: 'STOP',
  };

  // Trạng thái bộ điều khiển
  const state = {
    currentDir: 'STOP',
    pwm: 180,
    activePointerSource: null, // 'TOUCH' | 'MOUSE' | 'KEYBOARD' | null
    activeKey: null,
    mode: 'local', // 'local' | 'esp32'
    esp32BaseUrl: 'http://192.168.4.1',
    pwmThrottleTimer: null,
  };

  // Tham chiếu DOM
  const dom = {
    statusLed: document.getElementById('status-led'),
    endpointSubtitle: document.getElementById('endpoint-subtitle'),
    connectionMode: document.getElementById('connection-mode'),
    esp32IpInput: document.getElementById('esp32-ip-input'),
    inputSourceBadge: document.getElementById('input-source-badge'),
    stateDisplay: document.getElementById('state-display'),
    commandCodeDisplay: document.getElementById('command-code-display'),
    pwmDutyDisplay: document.getElementById('pwm-duty-display'),
    pwmPercentDisplay: document.getElementById('pwm-percent-display'),
    pwmSlider: document.getElementById('pwm-slider'),
    pwmSliderLabel: document.getElementById('pwm-slider-label'),
    leftMotorReadout: document.getElementById('left-motor-readout'),
    rightMotorReadout: document.getElementById('right-motor-readout'),
    wheels: {
      fl: document.getElementById('wheel-fl'),
      rl: document.getElementById('wheel-rl'),
      fr: document.getElementById('wheel-fr'),
      rr: document.getElementById('wheel-rr'),
    },
    dirButtons: {
      FORWARD: document.getElementById('btn-forward'),
      BACKWARD: document.getElementById('btn-backward'),
      LEFT: document.getElementById('btn-left'),
      RIGHT: document.getElementById('btn-right'),
    },
    stopButtons: [
      document.getElementById('btn-stop-center'),
      document.getElementById('btn-emergency-stop'),
    ],
    presetButtons: Array.from(document.querySelectorAll('.preset-btn')),
    lastRequestLog: document.getElementById('last-request-log'),
    latencyReadout: document.getElementById('latency-readout'),
  };

  /**
   * Xác định URL gốc để gửi lệnh điều khiển
   */
  function getBaseUrl() {
    if (state.mode === 'esp32') {
      return state.esp32BaseUrl.replace(/\/+$/, '');
    }
    return '';
  }

  /**
   * Gửi lệnh HTTP GET tới Localhost Server hoặc ESP32 WebServer
   * Định dạng chuẩn ESP32: GET /action?dir=F&pwm=180
   */
  async function transmitCommand(dirKey, sourceLabel = 'UI') {
    const meta = DIRECTION_META[dirKey] || DIRECTION_META.STOP;
    const effectivePwm = dirKey === 'STOP' ? 0 : state.pwm;
    const endpoint = `${getBaseUrl()}/action?dir=${encodeURIComponent(meta.code)}&pwm=${effectivePwm}`;
    const startedAt = performance.now();

    dom.lastRequestLog.textContent = `GET ${endpoint} (${sourceLabel})`;

    try {
      const response = await fetch(endpoint, {
        method: 'GET',
        cache: 'no-store',
      });
      const elapsed = Math.round(performance.now() - startedAt);
      if (!response.ok) {
        throw new Error(`HTTP ${response.status}`);
      }
      dom.statusLed.classList.remove('is-error');
      dom.latencyReadout.textContent = `Phản hồi: ${elapsed} ms`;
    } catch (err) {
      dom.statusLed.classList.add('is-error');
      dom.latencyReadout.textContent = `Lỗi kết nối (${err.message})`;
    }
  }

  /**
   * Cập nhật hiển thị bánh xe, kênh động cơ ENA/ENB và trạng thái trên màn hình
   */
  function renderTelemetry() {
    const meta = DIRECTION_META[state.currentDir] || DIRECTION_META.STOP;
    const isMoving = state.currentDir !== 'STOP' && state.pwm > 0;

    // Đèn LED & nhãn trạng thái chính
    dom.statusLed.classList.toggle('is-moving', isMoving);
    dom.stateDisplay.textContent = meta.label;
    dom.stateDisplay.classList.toggle('state-moving', isMoving);
    dom.stateDisplay.classList.toggle('state-stopped', !isMoving);
    dom.commandCodeDisplay.textContent = `Lệnh: ${state.currentDir} (${meta.code})`;

    // Nguồn giữ nút
    if (state.activePointerSource && state.currentDir !== 'STOP') {
      dom.inputSourceBadge.textContent = `GIỮ: ${state.activePointerSource}`;
      dom.inputSourceBadge.classList.add('active');
    } else {
      dom.inputSourceBadge.textContent = 'ĐÃ NHẢ (DỪNG)';
      dom.inputSourceBadge.classList.remove('active');
    }

    // Kênh động cơ Trái (ENA) và Phải (ENB)
    const leftPwm = Math.round(Math.abs(meta.leftFactor) * state.pwm);
    const rightPwm = Math.round(Math.abs(meta.rightFactor) * state.pwm);

    const formatChannel = (factor, pwmVal) => {
      if (factor === 0 || pwmVal === 0) return '0 PWM • DỪNG';
      return `${pwmVal} PWM • ${factor > 0 ? 'TIẾN' : 'LÙI'}`;
    };

    dom.leftMotorReadout.textContent = formatChannel(meta.leftFactor, leftPwm);
    dom.rightMotorReadout.textContent = formatChannel(meta.rightFactor, rightPwm);

    // Đổi màu 4 bánh xe trên sơ đồ SVG
    const applyWheelClass = (el, factor) => {
      el.classList.remove('forward', 'backward');
      if (state.pwm === 0 || factor === 0) return;
      el.classList.add(factor > 0 ? 'forward' : 'backward');
    };

    applyWheelClass(dom.wheels.fl, meta.leftFactor);
    applyWheelClass(dom.wheels.rl, meta.leftFactor);
    applyWheelClass(dom.wheels.fr, meta.rightFactor);
    applyWheelClass(dom.wheels.rr, meta.rightFactor);

    // Trạng thái nhấn vật lý của các nút điều hướng
    Object.entries(dom.dirButtons).forEach(([dir, btn]) => {
      btn.classList.toggle('is-pressed', state.currentDir === dir);
    });
  }

  /**
   * Cập nhật giao diện thanh trượt PWM
   */
  function renderPwmUI() {
    const percent = Math.round((state.pwm / 255) * 100);
    dom.pwmSlider.value = String(state.pwm);
    dom.pwmSlider.style.setProperty('--pwm-percent', `${percent}%`);
    dom.pwmSliderLabel.textContent = `${state.pwm} PWM (${percent}%)`;
    dom.pwmDutyDisplay.textContent = `${state.pwm} / 255`;
    dom.pwmPercentDisplay.textContent = `Công suất: ${percent}%`;

    dom.presetButtons.forEach((btn) => {
      const presetVal = Number(btn.dataset.pwm);
      btn.classList.toggle('is-active', presetVal === state.pwm);
    });
  }

  /**
   * Kích hoạt chạy theo hướng khi BẮT ĐẦU GIỮ (touchstart / mousedown / keydown)
   */
  function startHoldMove(dirKey, source) {
    if (!DIRECTION_META[dirKey] || dirKey === 'STOP') {
      triggerStop(source);
      return;
    }

    if (state.currentDir === dirKey && state.activePointerSource === source) {
      return;
    }

    state.currentDir = dirKey;
    state.activePointerSource = source;
    renderTelemetry();
    transmitCommand(dirKey, source);
  }

  /**
   * Dừng xe ngay lập tức khi NHẢ NÚT (touchend / touchcancel / mouseup / keyup) hoặc bấm DỪNG
   */
  function triggerStop(source = 'STOP') {
    const wasAlreadyStopped = state.currentDir === 'STOP' && state.activePointerSource === null;
    state.currentDir = 'STOP';
    state.activePointerSource = null;
    state.activeKey = null;
    renderTelemetry();

    if (!wasAlreadyStopped || source === 'BUTTON_STOP') {
      transmitCommand('STOP', source);
    }
  }

  /**
   * Gắn sự kiện Cảm ứng (touchstart / touchend / touchcancel) & Chuột cho các nút điều hướng
   */
  function bindDirectionButtons() {
    Object.entries(dom.dirButtons).forEach(([dirKey, btn]) => {
      // 1. Sự kiện cảm ứng chuẩn cho điện thoại / máy tính bảng: Giữ là chạy, nhả là dừng
      btn.addEventListener(
        'touchstart',
        (e) => {
          e.preventDefault(); // Chặn cuộn trang, zoom và sự kiện mouse giả lập
          startHoldMove(dirKey, 'TOUCHSTART');
        },
        { passive: false }
      );

      btn.addEventListener(
        'touchend',
        (e) => {
          e.preventDefault();
          triggerStop('TOUCHEND');
        },
        { passive: false }
      );

      btn.addEventListener(
        'touchcancel',
        (e) => {
          e.preventDefault();
          triggerStop('TOUCHCANCEL');
        },
        { passive: false }
      );

      // 2. Hỗ trợ kiểm thử bằng chuột trên máy tính (Desktop Localhost)
      btn.addEventListener('mousedown', (e) => {
        if (e.button !== 0) return;
        startHoldMove(dirKey, 'MOUSEDOWN');
      });

      btn.addEventListener('mouseup', () => {
        if (state.activePointerSource === 'MOUSEDOWN') {
          triggerStop('MOUSEUP');
        }
      });

      btn.addEventListener('mouseleave', () => {
        if (state.activePointerSource === 'MOUSEDOWN' && state.currentDir === dirKey) {
          triggerStop('MOUSELEAVE');
        }
      });

      // Chặn menu chuột phải khi nhấn giữ lâu trên màn hình cảm ứng Android/iOS
      btn.addEventListener('contextmenu', (e) => e.preventDefault());
    });

    // Nút DỪNG trung tâm & Nút PHANH KHẨN CẤP
    dom.stopButtons.forEach((stopBtn) => {
      stopBtn.addEventListener(
        'touchstart',
        (e) => {
          e.preventDefault();
          stopBtn.classList.add('is-pressed');
          triggerStop('BUTTON_STOP');
        },
        { passive: false }
      );

      stopBtn.addEventListener(
        'touchend',
        (e) => {
          e.preventDefault();
          stopBtn.classList.remove('is-pressed');
        },
        { passive: false }
      );

      stopBtn.addEventListener('mousedown', (e) => {
        if (e.button !== 0) return;
        stopBtn.classList.add('is-pressed');
        triggerStop('BUTTON_STOP');
      });

      stopBtn.addEventListener('mouseup', () => stopBtn.classList.remove('is-pressed'));
      stopBtn.addEventListener('mouseleave', () => stopBtn.classList.remove('is-pressed'));
      stopBtn.addEventListener('contextmenu', (e) => e.preventDefault());
    });

    // Cơ chế an toàn toàn cục: Nhả chuột ngoài vùng nút hoặc mất tiêu điểm cửa sổ -> Dừng xe ngay
    window.addEventListener('mouseup', () => {
      if (state.activePointerSource === 'MOUSEDOWN') {
        triggerStop('WINDOW_MOUSEUP');
      }
    });

    window.addEventListener('blur', () => {
      if (state.currentDir !== 'STOP') {
        triggerStop('SAFETY_BLUR');
      }
    });

    document.addEventListener('visibilitychange', () => {
      if (document.hidden && state.currentDir !== 'STOP') {
        triggerStop('TAB_HIDDEN');
      }
    });
  }

  /**
   * Gắn sự kiện bàn phím (WASD / Phím mũi tên / Space) phục vụ test nhanh trên PC
   */
  function bindKeyboardShortcuts() {
    window.addEventListener('keydown', (e) => {
      if (document.activeElement === dom.esp32IpInput) return;

      const mappedDir = KEY_BINDINGS[e.code];
      if (!mappedDir) return;

      e.preventDefault();
      if (e.repeat) return; // Tránh gửi lặp gói tin khi giữ phím

      if (mappedDir === 'STOP') {
        triggerStop('KEY_SPACE');
      } else {
        state.activeKey = e.code;
        startHoldMove(mappedDir, `KEY_${e.code.replace('Key', '').replace('Arrow', '').toUpperCase()}`);
      }
    });

    window.addEventListener('keyup', (e) => {
      if (document.activeElement === dom.esp32IpInput) return;
      if (state.activeKey && e.code === state.activeKey) {
        e.preventDefault();
        triggerStop('KEYUP');
      }
    });
  }

  /**
   * Gắn sự kiện cho thanh trượt chỉnh tốc độ PWM (0 - 255) và các mức đặt sẵn
   */
  function bindPwmControls() {
    const syncPwmToDevice = (immediate = false) => {
      if (state.pwmThrottleTimer) {
        clearTimeout(state.pwmThrottleTimer);
        state.pwmThrottleTimer = null;
      }

      const sendUpdate = async () => {
        // Nếu xe đang chạy, cập nhật luôn lệnh hướng kèm xung PWM mới; nếu dừng, cập nhật mức PWM chờ
        if (state.currentDir !== 'STOP') {
          await transmitCommand(state.currentDir, 'PWM_LIVE');
        } else {
          const endpoint = `${getBaseUrl()}/pwm?val=${state.pwm}`;
          const startedAt = performance.now();
          dom.lastRequestLog.textContent = `GET ${endpoint} (PWM_SET)`;
          try {
            const res = await fetch(endpoint, { method: 'GET', cache: 'no-store' });
            if (!res.ok) throw new Error(`HTTP ${res.status}`);
            dom.statusLed.classList.remove('is-error');
            dom.latencyReadout.textContent = `Phản hồi: ${Math.round(performance.now() - startedAt)} ms`;
          } catch (err) {
            dom.statusLed.classList.add('is-error');
            dom.latencyReadout.textContent = `Lỗi kết nối (${err.message})`;
          }
        }
      };

      if (immediate) {
        sendUpdate();
      } else {
        state.pwmThrottleTimer = setTimeout(sendUpdate, 65);
      }
    };

    dom.pwmSlider.addEventListener('input', (e) => {
      state.pwm = Number(e.target.value);
      renderPwmUI();
      renderTelemetry();
      syncPwmToDevice(false);
    });

    dom.pwmSlider.addEventListener('change', (e) => {
      state.pwm = Number(e.target.value);
      renderPwmUI();
      renderTelemetry();
      syncPwmToDevice(true);
    });

    dom.presetButtons.forEach((btn) => {
      btn.addEventListener('click', () => {
        state.pwm = Number(btn.dataset.pwm);
        renderPwmUI();
        renderTelemetry();
        syncPwmToDevice(true);
      });
    });
  }

  /**
   * Cấu hình chế độ kết nối (Localhost Simulator hoặc ESP32 IP trực tiếp)
   */
  function bindConnectionSelector() {
    const updateConnectionSubtitle = () => {
      if (state.mode === 'esp32') {
        dom.esp32IpInput.hidden = false;
        dom.endpointSubtitle.textContent = `Mục tiêu: ${state.esp32BaseUrl}`;
      } else {
        dom.esp32IpInput.hidden = true;
        dom.endpointSubtitle.textContent = 'Chế độ: Localhost ESP32 Simulator';
      }
    };

    dom.connectionMode.addEventListener('change', (e) => {
      triggerStop('MODE_SWITCH');
      state.mode = e.target.value;
      updateConnectionSubtitle();
    });

    dom.esp32IpInput.addEventListener('input', (e) => {
      const val = e.target.value.trim();
      state.esp32BaseUrl = val.startsWith('http') ? val : `http://${val}`;
      updateConnectionSubtitle();
    });
  }

  // Khởi tạo toàn bộ tay cầm
  function init() {
    renderPwmUI();
    renderTelemetry();
    bindDirectionButtons();
    bindKeyboardShortcuts();
    bindPwmControls();
    bindConnectionSelector();
  }

  init();
})();

</script>
</body>
</html>

)rawliteral";

#endif // WEB_UI_H
