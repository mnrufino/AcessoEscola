// Servidor local simples para o AcessoEscola.
// Sem dependencias externas: requer apenas Node.js.
// Uso: node serve.js [pasta] [porta]   (padrao: esta pasta, porta 8090)
'use strict';
const http = require('http');
const fs = require('fs');
const path = require('path');

const root = path.resolve(process.argv[2] || __dirname);
const port = Number(process.argv[3] || process.env.PORT || 8090);
const host = '127.0.0.1'; // acessivel apenas neste computador

const types = {
  '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8',
  '.css': 'text/css; charset=utf-8', '.json': 'application/json; charset=utf-8',
  '.svg': 'image/svg+xml', '.png': 'image/png', '.jpg': 'image/jpeg',
  '.jpeg': 'image/jpeg', '.ico': 'image/x-icon', '.md': 'text/markdown; charset=utf-8',
  '.txt': 'text/plain; charset=utf-8', '.webmanifest': 'application/manifest+json'
};

http.createServer((req, res) => {
  let urlPath;
  try { urlPath = decodeURIComponent(new URL(req.url, 'http://x').pathname); }
  catch (e) { res.writeHead(400); return res.end('Requisicao invalida'); }
  if (urlPath.endsWith('/')) urlPath += 'index.html';
  const file = path.join(root, path.normalize(urlPath));
  if (file !== root && !file.startsWith(root + path.sep)) { res.writeHead(403); return res.end('Proibido'); }
  fs.readFile(file, (err, data) => {
    if (err) { res.writeHead(404, { 'Content-Type': 'text/plain; charset=utf-8' }); return res.end('Nao encontrado'); }
    res.writeHead(200, { 'Content-Type': types[path.extname(file).toLowerCase()] || 'application/octet-stream', 'Cache-Control': 'no-cache' });
    res.end(data);
  });
}).listen(port, host, () => {
  console.log("AcessoEscola - controle de acesso RFID");
  console.log('Servindo: ' + root);
  console.log('Abra: http://localhost:' + port + '/');
  console.log('Para parar: feche esta janela ou pressione Ctrl+C');
}).on('error', (e) => {
  console.error(e.code === 'EADDRINUSE' ? 'A porta ' + port + ' ja esta em uso (o servidor talvez ja esteja aberto).' : e.message);
  process.exitCode = 1;
});
