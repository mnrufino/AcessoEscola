@echo off
title AcessoEscola - Servidor local (porta 8091)
cd /d "%~dp0"
where node >nul 2>nul || (echo Node.js nao encontrado. Instale em https://nodejs.org ou abra o index.html direto no Chrome. && pause && exit /b 1)
start "" "http://localhost:8091/"
node serve.js
pause
