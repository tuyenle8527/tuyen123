const fs = require('fs');
const path = require('path');

const rootDir = path.resolve(__dirname, '..');
const html = fs.readFileSync(path.join(rootDir, 'index.html'), 'utf8');
const css = fs.readFileSync(path.join(rootDir, 'index.css'), 'utf8');
const js = fs.readFileSync(path.join(rootDir, 'app.js'), 'utf8');

const inlinedHtml = html
  .replace('<link rel="stylesheet" href="index.css" />', () => `<style>\n${css}\n</style>`)
  .replace('<script src="app.js"></script>', () => `<script>\n${js}\n</script>`);

const headerContent = `#ifndef WEB_UI_H
#define WEB_UI_H

#include <pgmspace.h>

const char INDEX_HTML[] PROGMEM = R"rawliteral(
${inlinedHtml}
)rawliteral";

#endif // WEB_UI_H
`;

const outPath = path.join(rootDir, 'esp32', 'web_ui.h');
fs.mkdirSync(path.dirname(outPath), { recursive: true });
fs.writeFileSync(outPath, headerContent, 'utf8');
console.log('Generated ESP32 PROGMEM header:', outPath);
