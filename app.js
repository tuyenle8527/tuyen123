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
