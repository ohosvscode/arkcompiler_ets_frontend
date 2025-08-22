const fs = require('fs-extra');
const path = require('path');

const FROM = path.join(__dirname, '..', 'resources');
const TO   = path.join(__dirname, '..', 'dist', 'resources');

fs.copySync(FROM, TO, { overwrite: true });
console.log('[build] copied resources → dist/resources');
