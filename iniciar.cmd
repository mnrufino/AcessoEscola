@echo off
title AcessoEscola - Servidor local (porta 8090)
cd /d "%~dp0"
where node >nul 2>nul || (echo Node.js nao encontrado. Instale em https://nodejs.org ou abra o index.html direto no Chrome. && pause && exit /b 1)
start "" "http://localhost:8090/"
node serve.js
pause
