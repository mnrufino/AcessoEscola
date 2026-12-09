// GERADO AUTOMATICAMENTE por ferramentas/gerar_painel.py a partir de painel/index.html
// Nao edite aqui: edite painel/index.html e rode o script de novo.
#pragma once
#include <Arduino.h>

const char PAINEL_HTML[] PROGMEM = R"PAINEL(<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>AcessoEscola</title>
<style>
  :root{--navy:#142238;--blue:#2457d6;--bg:#f3f5f9;--card:#fff;--text:#1d2633;--muted:#6b7686;--line:#e2e6ee;--ok:#1e8e4e;--okbg:#e5f5ec;--bad:#c7362f;--badbg:#fbe9e8;--warn:#a86a00;--warnbg:#fff4dc}
  *{box-sizing:border-box}
  body{margin:0;font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;background:var(--bg);color:var(--text);font-size:15px}
  header{background:var(--navy);color:#fff;padding:14px 20px;display:flex;align-items:center;gap:14px;flex-wrap:wrap}
  header h1{font-size:18px;margin:0;font-weight:600}
  header h1 small{font-weight:400;opacity:.7;font-size:13px;margin-left:6px}
  nav{display:flex;gap:4px;margin-left:auto;flex-wrap:wrap}
  nav button{background:transparent;color:#cfd8e8;border:0;padding:8px 12px;border-radius:6px;cursor:pointer;font-size:14px}
  nav button.on{background:var(--blue);color:#fff}
  .pill{display:inline-flex;align-items:center;gap:6px;font-size:12px;padding:4px 10px;border-radius:99px;background:#24344f;color:#cfd8e8}
  .pill i{width:8px;height:8px;border-radius:50%;background:#e0574f;display:inline-block}
  .pill.on i{background:#3ddc84}
  main{max-width:1100px;margin:0 auto;padding:20px}
  section{display:none}section.on{display:block}
  .card{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:18px;margin-bottom:16px}
  .card h2{font-size:16px;margin:0 0 12px}
  .stats{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:12px;margin-bottom:16px}
  .stat{background:var(--card);border:1px solid var(--line);border-radius:10px;padding:14px}
  .stat b{display:block;font-size:26px}.stat span{font-size:12px;color:var(--muted);text-transform:uppercase;letter-spacing:.03em}
  .last{display:block;padding:16px;border-radius:10px;font-size:18px;font-weight:600}
  .last.ok{background:var(--okbg);color:var(--ok)}.last.bad{background:var(--badbg);color:var(--bad)}.last.idle{background:var(--bg);color:var(--muted);font-weight:400;font-size:15px}
  .last small{display:block;font-weight:400;font-size:13px;opacity:.85;margin-top:4px}
  table{width:100%;border-collapse:collapse;font-size:14px}
  th,td{text-align:left;padding:8px 10px;border-bottom:1px solid var(--line)}
  th{font-size:12px;color:var(--muted);text-transform:uppercase;font-weight:600}
  .tag{font-size:12px;padding:2px 8px;border-radius:99px;font-weight:600}
  .tag.ok{background:var(--okbg);color:var(--ok)}.tag.bad{background:var(--badbg);color:var(--bad)}.tag.warn{background:var(--warnbg);color:var(--warn)}
  .row{display:flex;gap:10px;flex-wrap:wrap;align-items:flex-end}
  .row>div{flex:1;min-width:160px}
  label{display:block;font-size:12px;color:var(--muted);margin-bottom:4px}
  input,select{width:100%;padding:9px 10px;border:1px solid var(--line);border-radius:6px;font-size:14px;background:#fff}
  input:focus,select:focus{outline:2px solid var(--blue);outline-offset:-1px}
  button.b{background:var(--blue);color:#fff;border:0;padding:9px 14px;border-radius:6px;cursor:pointer;font-size:14px;white-space:nowrap}
  button.b.sec{background:#fff;color:var(--text);border:1px solid var(--line)}
  button.b.red{background:var(--bad)}
  button.b:disabled{opacity:.5;cursor:not-allowed}
  button.l{background:none;border:0;color:var(--blue);cursor:pointer;padding:2px 4px;font-size:13px}
  button.l.red{color:var(--bad)}
  .muted{color:var(--muted);font-size:13px}
  .alert{padding:10px 12px;border-radius:8px;font-size:13px;margin-bottom:12px}
  .alert.warn{background:var(--warnbg);color:var(--warn)}.alert.bad{background:var(--badbg);color:var(--bad)}
  dl{display:grid;grid-template-columns:max-content 1fr;gap:6px 14px;margin:0;font-size:14px}dt{color:var(--muted)}dd{margin:0}
  #toast{position:fixed;bottom:20px;right:20px;background:var(--navy);color:#fff;padding:10px 16px;border-radius:8px;font-size:14px;opacity:0;transition:opacity .2s;pointer-events:none;max-width:320px}
  #toast.show{opacity:1}
  .wait{animation:pulse 1s infinite}@keyframes pulse{50%{opacity:.5}}
  @media(max-width:700px){nav{margin-left:0;width:100%}td,th{padding:6px}.hide-sm{display:none}}
</style>
</head>
<body>
<header>
  <h1 id="titulo">AcessoEscola <small>controle de acesso RFID</small></h1>
  <span class="pill" id="pill"><i></i><span id="pillTxt">Conectando…</span></span>
  <nav>
    <button data-tab="painel" class="on">Painel</button>
    <button data-tab="usuarios">Usuários</button>
    <button data-tab="relatorio">Relatório e backup</button>
    <button data-tab="config">Configurações</button>
  </nav>
</header>

<main>
  <div id="avisoSenha" class="alert warn" style="display:none">As senhas ainda são as de fábrica. Troque em <b>Configurações</b> para ninguém mais entrar no painel ou na rede do equipamento.</div>
  <div id="avisoRfid" class="alert bad" style="display:none">O leitor RFID não respondeu ao ligar. Confira a ligação dos fios e a pinagem do firmware.</div>

  <!-- PAINEL -->
  <section id="painel" class="on">
    <div class="stats">
      <div class="stat"><span>Usuários</span><b id="sUsers">-</b></div>
      <div class="stat"><span>Autorizados hoje</span><b id="sOk">-</b></div>
      <div class="stat"><span>Negados hoje</span><b id="sBad">-</b></div>
      <div class="stat"><span>Bloqueados</span><b id="sBlock">-</b></div>
    </div>
    <div class="card">
      <h2>Último acesso</h2>
      <div id="last" class="last idle">Aproxime um cartão do leitor.</div>
      <div class="row" style="margin-top:12px">
        <div><label>Teste sem cartão: digite um UID</label><input id="manualUid" placeholder="Ex.: A1B2C3D4"></div>
        <button class="b sec" id="btnManual">Simular leitura</button>
      </div>
    </div>
    <div class="card">
      <h2>Acessos recentes</h2>
      <table><thead><tr><th>Data/hora</th><th>Usuário</th><th class="hide-sm">UID</th><th>Resultado</th></tr></thead><tbody id="recent"></tbody></table>
    </div>
  </section>

  <!-- USUARIOS -->
  <section id="usuarios">
    <div class="card">
      <h2 id="formTitle">Novo usuário</h2>
      <div class="row">
        <div><label>Nome *</label><input id="fNome" maxlength="80"></div>
        <div><label>Matrícula</label><input id="fMat" maxlength="30"></div>
        <div><label>UID do cartão *</label><input id="fUid" maxlength="20" placeholder="Leia ou digite"></div>
        <button class="b sec" id="btnLerUid">Ler cartão</button>
      </div>
      <div class="row" style="margin-top:10px">
        <button class="b" id="btnSalvar">Salvar</button>
        <button class="b sec" id="btnCancelar" style="display:none">Cancelar edição</button>
        <span class="muted" id="limite"></span>
      </div>
    </div>
    <div class="card">
      <div class="row" style="margin-bottom:10px"><div><input id="busca" placeholder="Buscar por nome, matrícula ou UID"></div></div>
      <table><thead><tr><th>Nome</th><th class="hide-sm">Matrícula</th><th>UID</th><th>Situação</th><th></th></tr></thead><tbody id="lista"></tbody></table>
    </div>
  </section>

  <!-- RELATORIO -->
  <section id="relatorio">
    <div class="card">
      <h2>Relatório de acessos</h2>
      <div class="row">
        <div><label>De</label><input type="date" id="rDe"></div>
        <div><label>Até</label><input type="date" id="rAte"></div>
        <div><label>Resultado</label><select id="rRes"><option value="">Todos</option><option value="AUTORIZADO">Autorizado</option><option value="NEGADO">Negado</option></select></div>
        <div><label>Buscar</label><input id="rBusca" placeholder="Nome ou UID"></div>
        <button class="b sec" id="btnCsv">Exportar CSV</button>
      </div>
      <p class="muted" id="rTotal"></p>
      <table><thead><tr><th>Data/hora</th><th>Usuário</th><th class="hide-sm">UID</th><th>Resultado</th><th class="hide-sm">Motivo</th></tr></thead><tbody id="rLista"></tbody></table>
    </div>
    <div class="card">
      <h2>Backup</h2>
      <p class="muted">Os cadastros e o histórico ficam gravados no próprio equipamento. Exporte o backup para guardar uma cópia no computador. A restauração traz os usuários (o histórico do arquivo não é enviado de volta ao equipamento). Aceita também backups do AcessoEscola para PC e do SmartAccess IoT.</p>
      <div class="row">
        <button class="b" id="btnExp">Exportar backup (JSON)</button>
        <button class="b sec" id="btnImpMerge">Restaurar usuários (juntar)</button>
        <button class="b sec" id="btnImpRepl">Restaurar usuários (substituir)</button>
        <button class="b red" id="btnLimparLog">Apagar histórico</button>
        <input type="file" id="fileImp" accept=".json,application/json" hidden>
      </div>
    </div>
  </section>

  <!-- CONFIG -->
  <section id="config">
    <div class="card">
      <h2>Equipamento</h2>
      <dl id="infoEq"></dl>
    </div>
    <div class="card">
      <h2>Rede e senhas</h2>
      <p class="muted">Deixe os campos de senha em branco para manter as atuais. Ao salvar, o equipamento reinicia; se mudar o nome ou a senha da rede, reconecte o celular/computador na rede nova.</p>
      <div class="row">
        <div><label>Nome do local</label><input id="cNome" maxlength="40" placeholder="Ex.: Portão principal"></div>
      </div>
      <h3 style="font-size:14px;margin:16px 0 8px">Rede própria do equipamento (sempre ligada)</h3>
      <div class="row">
        <div><label>Nome da rede</label><input id="cApSsid" maxlength="32"></div>
        <div><label>Nova senha da rede (8 a 63 caracteres)</label><input id="cApPass" type="password" maxlength="63" autocomplete="new-password"></div>
      </div>
      <h3 style="font-size:14px;margin:16px 0 8px">Entrar também numa rede existente (opcional)</h3>
      <p class="muted" style="margin-top:0">Só funciona com rede comum de nome + senha. Redes com página de login (portal) não funcionam no ESP32. Deixe o nome vazio para não usar.</p>
      <div class="row">
        <div><label>Nome da rede (SSID)</label><input id="cStaSsid" maxlength="32"></div>
        <div><label>Senha da rede</label><input id="cStaPass" type="password" maxlength="63" autocomplete="new-password"></div>
      </div>
      <h3 style="font-size:14px;margin:16px 0 8px">Senha do painel (usuário: admin)</h3>
      <div class="row">
        <div><label>Nova senha do painel</label><input id="cAdmin" type="password" maxlength="40" autocomplete="new-password"></div>
        <div><label>Repita a nova senha</label><input id="cAdmin2" type="password" maxlength="40" autocomplete="new-password"></div>
      </div>
      <div class="row" style="margin-top:14px"><button class="b" id="btnCfg">Salvar e reiniciar</button></div>
    </div>
  </section>
</main>
<div id="toast"></div>

<script>
'use strict';
var MAX_USERS = 30;
var st = { users: [], info: {}, events: [], seq: -1, online: false };

/* ===== Utilidades ===== */
function $(id) { return document.getElementById(id); }
function esc(s) { return String(s == null ? '' : s).replace(/[&<>"']/g, function (c) { return { '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]; }); }
function fmt(ts) { if (!ts) return 'sem hora'; var d = new Date(ts * 1000); return d.toLocaleDateString('pt-BR') + ' ' + d.toLocaleTimeString('pt-BR'); }
function dayKey(ts) { var d = new Date(ts * 1000); return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' + String(d.getDate()).padStart(2, '0'); }
var tt; function toast(m) { var t = $('toast'); t.textContent = m; t.classList.add('show'); clearTimeout(tt); tt = setTimeout(function () { t.classList.remove('show'); }, 3500); }
function download(name, text, type) {
  var a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([text], { type: type })); a.download = name;
  document.body.appendChild(a); a.click(); setTimeout(function () { URL.revokeObjectURL(a.href); a.remove(); }, 500);
}
function normUid(s) { return String(s || '').replace(/[\s:-]/g, '').toUpperCase(); }
function resTag(r) { return '<span class="tag ' + (r === 'AUTORIZADO' ? 'ok' : 'bad') + '">' + r + '</span>'; }
var MOTIVOS = { nao_cadastrado: 'Cartão não cadastrado', bloqueado: 'Usuário bloqueado', teste: 'Simulação' };
function motivoTxt(m) { return String(m || '').split(',').filter(Boolean).map(function (x) { return MOTIVOS[x] || x; }).join(' · '); }

/* ===== API ===== */
async function api(path, body) {
  var opt = body === undefined ? { cache: 'no-store' } : { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) };
  var r = await fetch(path, opt);
  var data = null; try { data = await r.json(); } catch (e) {}
  if (!r.ok) throw new Error((data && data.erro) || ('Erro ' + r.status));
  return data;
}
function setOnline(on) {
  st.online = on;
  $('pill').classList.toggle('on', on);
  $('pillTxt').textContent = on ? 'Equipamento online' : 'Sem conexão com o equipamento';
}
function parseEvents(txt) {
  return txt.split('\n').filter(Boolean).map(function (l) {
    var p = l.split(';');
    return { ts: +p[0] || 0, uid: p[1] || '', result: p[2] === 'A' ? 'AUTORIZADO' : 'NEGADO', motivo: p[3] || '', nome: p.slice(4).join(';') };
  });
}
async function loadAll() {
  var s = await api('/api/state');
  st.users = s.users; st.info = s.info; st.seq = s.seq; MAX_USERS = s.info.max || 30;
  var r = await fetch('/api/events', { cache: 'no-store' });
  st.events = parseEvents(await r.text());
  setOnline(true); render();
}
var capSeqSeen = null, captureOn = false;
async function poll() {
  try {
    var l = await api('/api/live');
    if (!st.online) setOnline(true);
    if (capSeqSeen === null) capSeqSeen = l.capSeq;
    if (l.capSeq !== capSeqSeen) {
      capSeqSeen = l.capSeq;
      if (captureOn) { $('fUid').value = l.capUid; toast('Cartão lido: ' + l.capUid); }
    }
    if (captureOn && !l.captura) stopCapture();
    if (l.seq !== st.seq) { showLast(l.last); await loadAll(); }
  } catch (e) { setOnline(false); }
}
function showLast(e) {
  if (!e || !e.uid) return;
  var ok = e.result === 'AUTORIZADO', el = $('last');
  el.className = 'last ' + (ok ? 'ok' : 'bad');
  el.innerHTML = (ok ? '✔ ' : '✖ ') + e.result + ' — ' + esc(e.nome || 'Desconhecido') +
    '<small>' + fmt(e.ts) + ' · UID ' + esc(e.uid) + (e.motivo ? ' · ' + esc(motivoTxt(e.motivo)) : '') + '</small>';
}

/* ===== Abas ===== */
document.querySelectorAll('nav button').forEach(function (b) { b.onclick = function () { showTab(b.dataset.tab); }; });
function showTab(t) {
  document.querySelectorAll('nav button').forEach(function (b) { b.classList.toggle('on', b.dataset.tab === t); });
  document.querySelectorAll('section').forEach(function (s) { s.classList.toggle('on', s.id === t); });
  location.hash = t; render();
  if (t === 'config') loadConfig();
}

/* ===== Painel ===== */
$('btnManual').onclick = async function () {
  var u = normUid($('manualUid').value); if (!u) return;
  try { await api('/api/simulate', { uid: u }); $('manualUid').value = ''; poll(); } catch (e) { toast(e.message); }
};
$('manualUid').onkeydown = function (e) { if (e.key === 'Enter') $('btnManual').click(); };

/* ===== Usuarios ===== */
var editId = null;
$('btnSalvar').onclick = async function () {
  var body = { id: editId || '', nome: $('fNome').value.trim(), matricula: $('fMat').value.trim(), uid: normUid($('fUid').value) };
  if (!body.nome) return toast('Informe o nome.');
  if (!/^[0-9A-F]{4,20}$/.test(body.uid)) return toast('UID inválido: use só letras A-F e números (4 a 20).');
  try { await api('/api/user', body); toast(editId ? 'Usuário atualizado.' : 'Usuário cadastrado.'); clearForm(); await loadAll(); }
  catch (e) { toast(e.message); }
};
function clearForm() { editId = null; $('fNome').value = $('fMat').value = $('fUid').value = ''; $('formTitle').textContent = 'Novo usuário'; $('btnCancelar').style.display = 'none'; stopCapture(); }
$('btnCancelar').onclick = clearForm;
function stopCapture() { captureOn = false; $('btnLerUid').textContent = 'Ler cartão'; $('btnLerUid').classList.remove('wait'); }
$('btnLerUid').onclick = async function () {
  var on = !captureOn;
  try {
    if (on) { var l = await api('/api/live'); capSeqSeen = l.capSeq; }  // referencia antes de ligar a captura
    await api('/api/capture', { on: on });
    captureOn = on;
    this.textContent = on ? 'Aproxime o cartão…' : 'Ler cartão'; this.classList.toggle('wait', on);
    if (on) toast('Aproxime o cartão do leitor (20 s).');
  } catch (e) { toast(e.message); }
};
$('busca').oninput = render;
$('lista').onclick = async function (e) {
  var b = e.target.closest('button[data-a]'); if (!b) return;
  var u = st.users.find(function (x) { return x.id === b.dataset.id; }); if (!u) return;
  try {
    if (b.dataset.a === 'edit') {
      editId = u.id; $('fNome').value = u.nome; $('fMat').value = u.matricula || ''; $('fUid').value = u.uid;
      $('formTitle').textContent = 'Editar: ' + u.nome; $('btnCancelar').style.display = ''; window.scrollTo(0, 0); return;
    }
    if (b.dataset.a === 'toggle') { await api('/api/user/toggle', { id: u.id }); toast(u.nome + (u.status === 'ativo' ? ' bloqueado.' : ' reativado.')); }
    if (b.dataset.a === 'del') {
      if (!confirm('Excluir ' + u.nome + '? O histórico de acessos é mantido.')) return;
      await api('/api/user/delete', { id: u.id }); if (editId === u.id) clearForm();
    }
    await loadAll();
  } catch (err) { toast(err.message); }
};

/* ===== Relatorio ===== */
function filtered() {
  var de = $('rDe').value, ate = $('rAte').value, res = $('rRes').value, q = $('rBusca').value.trim().toLowerCase();
  return st.events.filter(function (e) {
    if (de || ate) { if (!e.ts) return false; var k = dayKey(e.ts); if (de && k < de) return false; if (ate && k > ate) return false; }
    if (res && e.result !== res) return false;
    if (q && (e.nome || '').toLowerCase().indexOf(q) < 0 && e.uid.toLowerCase().indexOf(q) < 0) return false;
    return true;
  }).reverse();
}
['rDe', 'rAte', 'rRes', 'rBusca'].forEach(function (id) { $(id).oninput = render; });
$('btnCsv').onclick = function () {
  var rows = filtered(); if (!rows.length) return toast('Nada para exportar.');
  var q = function (s) { return '"' + String(s == null ? '' : s).replace(/"/g, '""') + '"'; };
  var csv = '﻿' + ['Data/hora', 'Usuario', 'UID', 'Resultado', 'Motivo'].join(';') + '\n' +
    rows.map(function (e) { return [fmt(e.ts), e.nome || 'Desconhecido', e.uid, e.result, motivoTxt(e.motivo)].map(q).join(';'); }).join('\n');
  download('acessoescola-acessos-' + dayKey(Date.now() / 1000) + '.csv', csv, 'text/csv;charset=utf-8');
};
$('btnExp').onclick = function () {
  var events = st.events.map(function (e) { return { ts: e.ts * 1000, uid: e.uid, nome: e.nome, result: e.result, motivo: motivoTxt(e.motivo), origem: 'equipamento' }; });
  download('acessoescola-backup-' + dayKey(Date.now() / 1000) + '.json',
    JSON.stringify({ app: 'AcessoEscola', versao: 2, exportado: new Date().toISOString(), equipamento: st.info.nome, users: st.users, events: events }, null, 2), 'application/json');
};
var importReplace = false;
$('btnImpMerge').onclick = function () { importReplace = false; $('fileImp').click(); };
$('btnImpRepl').onclick = function () { importReplace = true; $('fileImp').click(); };
$('fileImp').onchange = function () {
  var f = this.files[0]; this.value = ''; if (!f) return;
  var rd = new FileReader();
  rd.onload = async function () {
    var users; try { users = usersFromBackup(JSON.parse(rd.result)); } catch (e) { return toast('Arquivo inválido: ' + e.message); }
    if (!users.length) return toast('Nenhum usuário com cartão no arquivo.');
    if (importReplace && !confirm('Substituir TODOS os usuários do equipamento por ' + users.length + ' do arquivo?')) return;
    try { var r = await api('/api/restore', { replace: importReplace, users: users }); toast(r.add + ' usuário(s) restaurado(s)' + (r.skip ? ', ' + r.skip + ' ignorado(s)' : '') + '.'); await loadAll(); }
    catch (e) { toast(e.message); }
  };
  rd.readAsText(f);
};
// Aceita backup do equipamento, do AcessoEscola para PC e do SmartAccess IoT (app-local)
function usersFromBackup(d) {
  if (d && Array.isArray(d.users) && d.users.length && d.users[0].uid !== undefined) {
    return d.users.map(function (u) { return { nome: u.nome, matricula: u.matricula || '', uid: normUid(u.uid), status: u.status === 'bloqueado' ? 'bloqueado' : 'ativo' }; });
  }
  var s = d && d.data ? d.data : d;
  if (!s || !Array.isArray(s.users)) throw new Error('formato não reconhecido');
  var cards = s.cards || [], out = [];
  s.users.forEach(function (u) {
    var c = cards.find(function (c) { return c.userId === u.id && !/block|bloq/i.test(c.status || ''); }) || cards.find(function (c) { return c.userId === u.id; });
    if (!c) return;
    out.push({ nome: u.name || u.nome, matricula: u.registration || u.matricula || '', uid: normUid(c.uid),
      status: /^(ativo|active)$/i.test(u.status || '') && !/block|bloq/i.test(c.status || '') ? 'ativo' : 'bloqueado' });
  });
  return out;
}
$('btnLimparLog').onclick = async function () {
  if (!st.events.length) return toast('Histórico já está vazio.');
  if (!confirm('Apagar os ' + st.events.length + ' registros de acesso do equipamento? Exporte o CSV ou o backup antes, se precisar.')) return;
  try { await api('/api/events/clear', {}); toast('Histórico apagado.'); await loadAll(); } catch (e) { toast(e.message); }
};

/* ===== Configuracoes ===== */
async function loadConfig() {
  try { var c = await api('/api/config'); $('cNome').value = c.nome; $('cApSsid').value = c.apSsid; $('cStaSsid').value = c.staSsid || ''; }
  catch (e) { toast(e.message); }
}
$('btnCfg').onclick = async function () {
  var a1 = $('cAdmin').value, a2 = $('cAdmin2').value;
  if (a1 !== a2) return toast('As senhas do painel não conferem.');
  var body = { nome: $('cNome').value.trim(), apSsid: $('cApSsid').value.trim(), apPass: $('cApPass').value, staSsid: $('cStaSsid').value.trim(), staPass: $('cStaPass').value, adminPass: a1 };
  if (body.apPass && (body.apPass.length < 8 || body.apPass.length > 63)) return toast('A senha da rede precisa ter de 8 a 63 caracteres.');
  if (!confirm('Salvar e reiniciar o equipamento? O painel fica fora do ar por alguns segundos.')) return;
  try {
    await api('/api/config', body);
    toast('Salvo. Reiniciando…' + (body.apPass || body.apSsid !== st.info.apSsid ? ' Reconecte na rede "' + body.apSsid + '".' : ''));
    ['cApPass', 'cStaPass', 'cAdmin', 'cAdmin2'].forEach(function (id) { $(id).value = ''; });
  } catch (e) { toast(e.message); }
};

/* ===== Render ===== */
function render() {
  var inf = st.info, today = dayKey(Date.now() / 1000), ev = st.events;
  $('titulo').innerHTML = esc(inf.nome || 'AcessoEscola') + ' <small>controle de acesso RFID</small>';
  document.title = inf.nome || 'AcessoEscola';
  $('avisoSenha').style.display = inf.senhaPadrao ? '' : 'none';
  $('avisoRfid').style.display = inf.rfid === false ? '' : 'none';
  $('sUsers').textContent = st.users.length + ' / ' + MAX_USERS;
  $('sOk').textContent = ev.filter(function (e) { return e.ts && e.result === 'AUTORIZADO' && dayKey(e.ts) === today; }).length;
  $('sBad').textContent = ev.filter(function (e) { return e.ts && e.result === 'NEGADO' && dayKey(e.ts) === today; }).length;
  $('sBlock').textContent = st.users.filter(function (u) { return u.status !== 'ativo'; }).length;
  var rec = ev.slice(-15).reverse();
  $('recent').innerHTML = rec.length ? rec.map(function (e) {
    return '<tr><td>' + fmt(e.ts) + '</td><td>' + esc(e.nome || 'Desconhecido') + '</td><td class="hide-sm"><code>' + esc(e.uid) + '</code></td><td>' + resTag(e.result) + '</td></tr>';
  }).join('') : '<tr><td colspan="4" class="muted">Nenhum acesso registrado ainda.</td></tr>';

  var q = $('busca').value.trim().toLowerCase();
  var us = st.users.filter(function (u) { return !q || (u.nome + ' ' + (u.matricula || '') + ' ' + u.uid).toLowerCase().indexOf(q) >= 0; })
    .sort(function (a, b) { return a.nome.localeCompare(b.nome, 'pt-BR'); });
  $('lista').innerHTML = us.length ? us.map(function (u) {
    return '<tr><td>' + esc(u.nome) + '</td><td class="hide-sm">' + esc(u.matricula || '-') + '</td><td><code>' + esc(u.uid) + '</code></td><td>' +
      (u.status === 'ativo' ? '<span class="tag ok">Ativo</span>' : '<span class="tag warn">Bloqueado</span>') + '</td><td style="white-space:nowrap">' +
      '<button class="l" data-a="edit" data-id="' + esc(u.id) + '">Editar</button>' +
      '<button class="l" data-a="toggle" data-id="' + esc(u.id) + '">' + (u.status === 'ativo' ? 'Bloquear' : 'Reativar') + '</button>' +
      '<button class="l red" data-a="del" data-id="' + esc(u.id) + '">Excluir</button></td></tr>';
  }).join('') : '<tr><td colspan="5" class="muted">' + (st.users.length ? 'Nenhum resultado.' : 'Nenhum usuário cadastrado.') + '</td></tr>';
  $('limite').textContent = st.users.length + ' de ' + MAX_USERS + ' usuários';

  var rows = filtered();
  $('rTotal').textContent = rows.length + ' registro(s)' + (rows.length > 300 ? ' — mostrando os 300 mais recentes (o CSV traz todos)' : '');
  $('rLista').innerHTML = rows.slice(0, 300).map(function (e) {
    return '<tr><td>' + fmt(e.ts) + '</td><td>' + esc(e.nome || 'Desconhecido') + '</td><td class="hide-sm"><code>' + esc(e.uid) + '</code></td><td>' + resTag(e.result) + '</td><td class="hide-sm">' + esc(motivoTxt(e.motivo) || '-') + '</td></tr>';
  }).join('') || '<tr><td colspan="5" class="muted">Nenhum registro.</td></tr>';

  var up = inf.uptime || 0;
  $('infoEq').innerHTML =
    '<dt>Rede própria</dt><dd>' + esc(inf.apSsid || '-') + ' · http://' + esc(inf.apIp || '192.168.4.1') + '</dd>' +
    '<dt>Rede existente</dt><dd>' + (inf.staSsid ? esc(inf.staSsid) + (inf.staOk ? ' · conectado · http://' + esc(inf.staIp) : ' · não conectado') : 'não usada') + '</dd>' +
    '<dt>Endereço</dt><dd>http://acessoescola.local</dd>' +
    '<dt>Leitor RFID</dt><dd>' + (inf.rfid ? 'OK' : 'não encontrado') + '</dd>' +
    '<dt>Relógio</dt><dd>' + (inf.hora ? fmt(inf.hora) : 'não acertado (acerta ao abrir o painel)') + '</dd>' +
    '<dt>Ligado há</dt><dd>' + Math.floor(up / 3600) + ' h ' + Math.floor(up % 3600 / 60) + ' min</dd>' +
    '<dt>Acessos gravados</dt><dd>' + (inf.eventos || 0) + ' (guarda até 2000)</dd>';
}

/* ===== Inicio ===== */
(async function init() {
  var start = location.hash.slice(1);
  showTab(['painel', 'usuarios', 'relatorio', 'config'].indexOf(start) >= 0 ? start : 'painel');
  try { await api('/api/time', { epoch: Math.floor(Date.now() / 1000) }); } catch (e) {}
  try { await loadAll(); } catch (e) { setOnline(false); toast('Não foi possível falar com o equipamento.'); }
  setInterval(function () { if (!document.hidden) poll(); }, 1500);
})();
</script>
</body>
</html>
)PAINEL";
