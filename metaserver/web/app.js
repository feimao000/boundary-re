// ══════════════════════════════════════════════════════════════
//  边境社区版 · Web 控制台前端
// ══════════════════════════════════════════════════════════════

const API = location.origin;   // 和 Metaserver 同源（8000 端口）

const state = {
  steamId: null,
  name: null,
  roles: [],
  currentRoleId: null,
  slotKey: 'PrimaryWeapon',
  weapons: [],            // 当前角色的可用武器
  weaponInfo: {},         // 武器展示信息（类型中文 + 数值）
  gunWeaponId: null,      // 改枪面板选中的武器
  gunSlots: [],
};

// ── 工具 ──
const $ = sel => document.querySelector(sel);
const $$ = sel => Array.from(document.querySelectorAll(sel));

function escapeHtml(s) {
  return String(s).replace(/[&<>"']/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
}

function toast(msg, kind) {
  const t = $('#toast');
  t.textContent = msg;
  t.className = 'toast show' + (kind ? ' ' + kind : '');
  clearTimeout(toast._timer);
  toast._timer = setTimeout(() => { t.className = 'toast'; }, 2200);
}

async function api(path, opts) {
  const r = await fetch(API + path, opts);
  if (!r.ok) {
    let detail = 'HTTP ' + r.status;
    try { const j = await r.json(); detail = j.error || detail; } catch (e) {}
    throw new Error(detail);
  }
  return r.json();
}

async function post(path, body) {
  return api(path, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body)
  });
}

// 用武器 ID 生成稳定颜色（占位图标用）
function colorFor(id) {
  let h = 0;
  for (let i = 0; i < id.length; i++) h = (h * 31 + id.charCodeAt(i)) % 360;
  return `hsl(${h}, 58%, 55%)`;
}

// 武器图标：优先用 icons/<id>.png，没有就用彩色方块
function iconHtml(id, label, cls) {
  const color = colorFor(id);
  return `<div class="${cls}" style="background:${color}">
            <img src="icons/${encodeURIComponent(id)}.png" alt=""
                 style="width:100%;height:100%;object-fit:contain;display:none"
                 onload="this.style.display='block';this.parentNode.style.background='transparent'"
                 onerror="this.remove()">
            <span>${escapeHtml(label || '?')}</span>
          </div>`;
}

// ── 初始化 ──
async function init() {
  try {
    // 从 Metaserver 拿当前登录玩家
    const me = await api('/api/me');
    state.steamId = me.steamId64;
    state.name = me.displayName;
    $('#account').innerHTML = `账号 <span class="acc-name">${escapeHtml(state.name)}</span>`;
    await refreshAll();
  } catch (e) {
    $('#content').innerHTML = `<div class="empty-state">无法连接服务器：${escapeHtml(e.message)}<br><br>请先启动 Metaserver（边境.bat）</div>`;
  }
}

async function refreshAll() {
  await Promise.all([refreshStats(), refreshHistory()]);
}

async function refreshStats() {
  try {
    const d = await api('/api/progress/' + state.steamId);
    const s = d.stats || {};
    const unlocked = (d.weapons || []).filter(w => w.unlocked).length;
    $('#statMatches').textContent = s.MatchesPlayed || 0;
    $('#statKills').textContent = s.TotalKills || 0;
    $('#statDeaths').textContent = s.TotalDeaths || 0;
    $('#statScore').textContent = s.TotalScore || 0;
    $('#statUnlocked').textContent = unlocked + '/' + (d.weapons || []).length;
  } catch (e) { /* 静默 */ }
}

// ── 标签切换 ──
function switchTab(name) {
  $$('.tab').forEach(t => t.classList.toggle('active', t.dataset.tab === name));
  state.tab = name;
  renderCurrentTab();
}

function renderCurrentTab() {
  // 只剩战绩页（选角色/选武器交给游戏内的界面）
  renderHistory();
}

// ── 标签页 4：战绩 ──
async function renderHistory() {
  try {
    const d = await api('/api/progress/' + state.steamId);
    const matches = d.matches || [];
    if (matches.length === 0) {
      $('#content').innerHTML = '<div class="empty-state">还没有对局记录</div>';
      return;
    }
    let html = `<table class="history-table"><thead><tr>
      <th>时间</th><th>地图</th><th>击杀</th><th>死亡</th><th>得分</th>
    </tr></thead><tbody>`;
    for (const m of matches) {
      const t = new Date(m.EndedAt).toLocaleString('zh-CN');
      html += `<tr>
        <td>${escapeHtml(t)}</td>
        <td>${escapeHtml(m.Map || '-')}</td>
        <td>${m.Kills ?? '-'}</td>
        <td>${m.Deaths ?? '-'}</td>
        <td>${m.Score ?? '-'}</td>
      </tr>`;
    }
    html += `</tbody></table>`;
    $('#content').innerHTML = html;
  } catch (e) {
    $('#content').innerHTML = `<div class="empty-state">${escapeHtml(e.message)}</div>`;
  }
}

// ── 事件绑定 ──
$$('.tab').forEach(t => { t.onclick = () => switchTab(t.dataset.tab); });

$('#btnGunbench').onclick = async () => {
  const btn = $('#btnGunbench');
  btn.disabled = true;
  btn.textContent = '启动中…';
  try {
    const d = await post('/api/launch-gunbench', { steamId64: state.steamId });
    toast(d.message || '已启动', 'ok');
    $('#hint').textContent = d.hint || '';
  } catch (e) {
    toast('启动失败: ' + e.message, 'err');
  } finally {
    setTimeout(() => { btn.disabled = false; btn.textContent = '进入改枪界面'; }, 3000);
  }
};

$('#btnStart').onclick = async () => {
  const btn = $('#btnStart');
  btn.disabled = true;
  btn.textContent = '启动中…';
  try {
    const d = await post('/api/launch-match', { steamId64: state.steamId });
    toast(d.message || '已启动', 'ok');
    $('#hint').textContent = d.hint || '';
  } catch (e) {
    toast('启动失败: ' + e.message, 'err');
  } finally {
    setTimeout(() => { btn.disabled = false; btn.textContent = '开始游戏'; }, 3000);
  }
};

init();
