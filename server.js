const http = require('http');
const fs = require('fs');
const path = require('path');
const { URL } = require('url');

const PORT = Number(process.env.PORT) || 3000;
const ROOT_DIR = __dirname;

const MIME_TYPES = {
  '.html': 'text/html; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.js': 'application/javascript; charset=utf-8',
  '.json': 'application/json; charset=utf-8',
  '.svg': 'image/svg+xml',
  '.ico': 'image/x-icon',
};

// Trạng thái giả lập phần cứng ESP32 + Driver L298N
const esp32State = {
  dir: 'S', // F: Tiến, B: Lùi, L: Trái, R: Phải, S: Dừng
  pwm: 180,
  activePwm: 0,
  updatedAt: new Date().toISOString(),
};

function sendJson(res, statusCode, payload) {
  res.writeHead(statusCode, {
    'Content-Type': 'application/json; charset=utf-8',
    'Access-Control-Allow-Origin': '*',
    'Cache-Control': 'no-store',
  });
  res.end(JSON.stringify(payload));
}

const server = http.createServer((req, res) => {
  const parsedUrl = new URL(req.url, `http://${req.headers.host || 'localhost'}`);
  const pathname = parsedUrl.pathname;

  // CORS Preflight
  if (req.method === 'OPTIONS') {
    res.writeHead(204, {
      'Access-Control-Allow-Origin': '*',
      'Access-Control-Allow-Methods': 'GET, OPTIONS',
      'Access-Control-Allow-Headers': 'Content-Type',
    });
    res.end();
    return;
  }

  // Endpoint 1: Điều khiển hướng + tốc độ PWM (Chuẩn ESP32 WebServer: /action?dir=F&pwm=180)
  if (pathname === '/action') {
    const dir = (parsedUrl.searchParams.get('dir') || 'S').toUpperCase();
    const rawPwm = Number(parsedUrl.searchParams.get('pwm'));
    const validDirs = new Set(['F', 'B', 'L', 'R', 'S']);

    esp32State.dir = validDirs.has(dir) ? dir : 'S';
    if (!Number.isNaN(rawPwm)) {
      const clamped = Math.max(0, Math.min(255, Math.round(rawPwm)));
      if (esp32State.dir !== 'S') {
        esp32State.pwm = clamped;
      }
      esp32State.activePwm = esp32State.dir === 'S' ? 0 : clamped;
    } else {
      esp32State.activePwm = esp32State.dir === 'S' ? 0 : esp32State.pwm;
    }
    esp32State.updatedAt = new Date().toISOString();

    console.log(`[ESP32-SIM] ACTION -> dir=${esp32State.dir} | activePWM=${esp32State.activePwm}`);
    sendJson(res, 200, { ok: true, state: esp32State });
    return;
  }

  // Endpoint 2: Cập nhật giá trị thanh trượt tốc độ PWM (/pwm?val=180)
  if (pathname === '/pwm') {
    const rawVal = Number(parsedUrl.searchParams.get('val'));
    if (!Number.isNaN(rawVal)) {
      esp32State.pwm = Math.max(0, Math.min(255, Math.round(rawVal)));
      if (esp32State.dir !== 'S') {
        esp32State.activePwm = esp32State.pwm;
      }
    }
    esp32State.updatedAt = new Date().toISOString();

    console.log(`[ESP32-SIM] PWM    -> presetPWM=${esp32State.pwm}`);
    sendJson(res, 200, { ok: true, state: esp32State });
    return;
  }

  // Endpoint 3: Xem trạng thái hiện tại của xe (/status)
  if (pathname === '/status') {
    sendJson(res, 200, { ok: true, state: esp32State });
    return;
  }

  // Phục vụ tệp tĩnh (index.html, index.css, app.js)
  const relativePath = pathname === '/' ? 'index.html' : pathname.replace(/^\/+/, '');
  const safePath = path.normalize(path.join(ROOT_DIR, relativePath));

  if (!safePath.startsWith(ROOT_DIR)) {
    res.writeHead(403, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end('Forbidden');
    return;
  }

  fs.readFile(safePath, (err, content) => {
    if (err) {
      res.writeHead(err.code === 'ENOENT' ? 404 : 500, {
        'Content-Type': 'text/plain; charset=utf-8',
      });
      res.end(err.code === 'ENOENT' ? 'Not Found' : 'Internal Server Error');
      return;
    }

    const ext = path.extname(safePath).toLowerCase();
    res.writeHead(200, {
      'Content-Type': MIME_TYPES[ext] || 'application/octet-stream',
      'Cache-Control': 'no-cache',
    });
    res.end(content);
  });
});

server.listen(PORT, '0.0.0.0', () => {
  console.log(`ESP32 RC Car Controller Server running on port ${PORT}`);
});
