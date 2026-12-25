/* UI wiring: builds a live NeuroMesh from the textarea (mesh.js), renders it
 * into the #mesh SVG, and drives exactly three actions - insert, prune, fuse -
 * plus an explicit "apply global rules" step. This file only reflects mesh
 * state; all logic lives in mesh.js. Every action re-renders immediately -
 * no animation.
 */
const { parseStructure, randomStructureText, NeuroMesh } = window.StructureLib;

let mesh = null;
let selectedNeuronId = null;
let selectedSynapse = null; // { synapse, sourceId }
let lastLoggedIndex = 0;
let prevSnapshot = new Map(); // "layerId,r,c" -> {id, weight}, for flash detection

// The assignment's own Section 5.2 file format (see mesh.txt): line 1 is
// "N pruneThreshold fusionThreshold", then one "id weight" per line.
const SAMPLE = `4 15.0 20.0
1 4.0
2 9.0
3 2.0
4 7.0
5 1.0
6 8.0
7 3.0
8 6.0
9 5.0
10 10.0
11 2.5
12 6.5
13 3.5
14 8.5
15 1.5
16 7.5
17 4.5
18 9.5
19 2.2
20 5.5
21 6.2
22 3.8
23 7.8
24 1.8
25 9.8
26 10.0
27 12.0
28 30.0
29 1.2
30 5.5
31 4.1
32 8.3
33 2.7
34 6.9
35 3.1
36 7.4
37 1.9
38 8.1
39 4.6
40 9.2
41 2.8
42 6.1
43 3.9
44 7.6
45 5.0
46 23.0
47 19.0
48 16.0
49 15.0
50 18.4`;

// ---------------------------------------------------------------- geometry --
const CELL = 66, PAD_X = 46, BAND_GAP = 92, TOP_PAD = 30, LABEL_H = 34;

function layout() {
 const N = mesh.N || 1;
 const bandW = N * CELL;
 const width = bandW + PAD_X * 2;
 let y = TOP_PAD;
 const bands = [];
 for (const layer of mesh.layers) {
 const bandH = LABEL_H + N * CELL;
 bands.push({ layer, x: PAD_X, y, w: bandW, h: bandH });
 y += bandH + BAND_GAP;
 }
 return { width, height: Math.max(y - BAND_GAP + TOP_PAD, 200), bands };
}

function cellCenter(band, r, c) {
 return { x: band.x + c * CELL + CELL / 2, y: band.y + LABEL_H + r * CELL + CELL / 2 };
}

function svgEl(tag, attrs) {
 const el = document.createElementNS('http://www.w3.org/2000/svg', tag);
 for (const k in attrs) el.setAttribute(k, attrs[k]);
 return el;
}

function fmtNum(w) {
 if (Number.isInteger(w)) return String(w);
 return (Math.round(w * 100) / 100).toString();
}

// Mesh-dependent controls: disabled whenever there is no valid mesh (e.g. a
// parse error).
function setMeshOpsEnabled(enabled) {
 for (const id of ['opInsert', 'opPrune', 'opFuse', 'opRules', 'applyThreshBtn']) document.getElementById(id).disabled = !enabled;
}
// Load / Random must stay clickable even with no mesh (or a parse error) -
// they're how you get one in the first place.
function setLoadControlsEnabled(enabled) {
 for (const id of ['loadBtn', 'randomBtn']) document.getElementById(id).disabled = !enabled;
}

// ------------------------------------------------------------------ render --
function render() {
 const svg = document.getElementById('mesh');
 svg.innerHTML = '';
 if (!mesh) { renderLog(); renderInspector(); renderSelectedSynInfo(); return; }

 const { width, height, bands } = layout();
 svg.setAttribute('width', width);
 svg.setAttribute('height', height);
 svg.setAttribute('viewBox', `0 0 ${width} ${height}`);
 const bandByLayer = new Map(bands.map(b => [b.layer, b]));
 const nextSnapshot = new Map();

 // synapses (under everything)
 const synLayer = svgEl('g', {});
 svg.appendChild(synLayer);
 for (const band of bands) {
 const layer = band.layer;
 if (!layer.next) continue;
 const nextBand = bandByLayer.get(layer.next);
 for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) {
 const n = layer.grid[r][c];
 if (!n) continue;
 for (let s = n.head_axon; s; s = s.next_synapse) {
 const tp = mesh._findPosition(layer.next, s.target_neuron);
 if (!tp) continue;
 const p0 = cellCenter(band, r, c);
 const p1 = cellCenter(nextBand, tp.r, tp.c);
 const midY = (p0.y + p1.y) / 2;
 const path = svgEl('path', {
 d: `M ${p0.x} ${p0.y} C ${p0.x} ${midY}, ${p1.x} ${midY}, ${p1.x} ${p1.y}`,
 class: 'synapse' + (selectedSynapse && selectedSynapse.synapse === s ? ' selected' : ''),
 });
 path.addEventListener('click', (ev) => { ev.stopPropagation(); selectSynapse(s, n.id); });
 const title = svgEl('title', {});
 title.textContent = `${n.id} -> ${s.target_neuron.id}`;
 path.appendChild(title);
 synLayer.appendChild(path);
 }
 }
 }

 // layer bands
 for (const band of bands) {
 const layer = band.layer;
 svg.appendChild(svgEl('rect', {
 x: band.x - 14, y: band.y - 6, width: band.w + 28, height: band.h + 12,
 rx: 10, class: 'layerband',
 }));
 const label = svgEl('text', { x: band.x - 4, y: band.y + 12, class: 'layerlabel' });
 label.textContent = `Layer ${layer.layerId}`;
 svg.appendChild(label);
 const meta = svgEl('text', { x: band.x - 4, y: band.y + 24, class: 'layermeta' });
 meta.textContent = `count ${layer.count()}/${layer.N * layer.N}`;
 svg.appendChild(meta);

 // column weight headers - annotate ties / out-of-order
 const weights = Array.from({ length: layer.N }, (_, c) => layer.columnWeight(c));
 let flagged = false;
 for (let c = 0; c < layer.N; c++) {
 const tieWithNext = c < layer.N - 1 && weights[c] !== 0 && weights[c] >= weights[c + 1];
 const tieWithPrev = c > 0 && weights[c] !== 0 && weights[c] <= weights[c - 1];
 const warn = tieWithNext || tieWithPrev;
 if (warn) flagged = true;
 const t = svgEl('text', {
 x: band.x + c * CELL + CELL / 2, y: band.y + LABEL_H - 8,
 class: 'colweight' + (warn ? ' tiewarn' : ''),
 });
 t.textContent = weights[c];
 svg.appendChild(t);
 }
 if (flagged) {
 const note = svgEl('text', { x: band.x + band.w, y: band.y + LABEL_H - 8, 'text-anchor': 'end', class: 'ordernote' });
 note.textContent = 'not ascending / tied - see "Apply global rules"';
 svg.appendChild(note);
 }

 // intra-layer grid lines
 const gLines = svgEl('g', {});
 for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) {
 const n = layer.grid[r][c];
 if (!n) continue;
 const p0 = cellCenter(band, r, c);
 if (n.right) { const p1 = cellCenter(band, r, c + 1); gLines.appendChild(svgEl('line', { x1: p0.x, y1: p0.y, x2: p1.x, y2: p1.y, class: 'gridline' })); }
 if (n.down) { const p1 = cellCenter(band, r + 1, c); gLines.appendChild(svgEl('line', { x1: p0.x, y1: p0.y, x2: p1.x, y2: p1.y, class: 'gridline' })); }
 }
 svg.appendChild(gLines);

 // cells
 for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) {
 const n = layer.grid[r][c];
 const natural = cellCenter(band, r, c);
 const key = `${layer.layerId},${r},${c}`;
 if (!n) {
 svg.appendChild(svgEl('rect', {
 x: natural.x - CELL * 0.32, y: natural.y - CELL * 0.32, width: CELL * 0.64, height: CELL * 0.64,
 rx: 8, class: 'neuron-empty',
 }));
 continue;
 }
 nextSnapshot.set(key, { id: n.id, weight: n.weight });
 const prev = prevSnapshot.get(key);
 let flashClass = '';
 if (!prev) flashClass = ' flash-insert';
 else if (prev.id !== n.id || prev.weight !== n.weight) flashClass = ' flash-change';

 const { x, y } = natural;
 const over = n.weight > mesh.pruneThreshold;
 const circle = svgEl('circle', {
 cx: x, cy: y, r: CELL * 0.36,
 class: 'neuron' + (over ? ' over-threshold' : '') + (n.id === selectedNeuronId ? ' selected' : '') + flashClass,
 });
 circle.addEventListener('click', (ev) => { ev.stopPropagation(); selectNeuron(n.id); });
 svg.appendChild(circle);

 const idText = svgEl('text', { x, y: y - 2, class: 'neuron-label' });
 idText.textContent = n.id;
 svg.appendChild(idText);
 const wText = svgEl('text', { x, y: y + 12, class: 'neuron-sub' });
 wText.textContent = fmtNum(n.weight);
 svg.appendChild(wText);
 }
 }

 prevSnapshot = nextSnapshot;
 renderLog();
 renderInspector();
 renderSelectedSynInfo();
}

// ------------------------------------------------------------- interaction --
function selectNeuron(id) { selectedNeuronId = id; render(); }
function selectSynapse(synapse, sourceId) { selectedSynapse = { synapse, sourceId }; render(); }
document.getElementById('canvasWrap').addEventListener('click', () => { selectedNeuronId = null; render(); });

function findLoc(id) {
 if (!mesh) return null;
 for (const layer of mesh.layers) for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++)
 if (layer.grid[r][c] && layer.grid[r][c].id === id) return { layer, r, c, neuron: layer.grid[r][c] };
 return null;
}

function renderInspector() {
 const box = document.getElementById('inspector');
 if (selectedNeuronId === null || !mesh) { box.innerHTML = '<div class="hint">Click a neuron to see its id, weight, grid position, its four intra-layer pointers (up/down/left/right), and its outgoing synapse list (head_axon).</div>'; return; }
 const loc = findLoc(selectedNeuronId);
 if (!loc) { box.innerHTML = '<div class="hint">That neuron no longer exists.</div>'; return; }
 const n = loc.neuron;
 const kv = (k, v) => `<div class="kv"><b>${k}</b><span>${v}</span></div>`;
 let html = '';
 html += kv('id', n.id);
 html += kv('weight', fmtNum(n.weight));
 html += kv('layer', loc.layer.layerId);
 html += kv('row, col', `${loc.r}, ${loc.c}`);
 html += kv('up', n.up ? n.up.id : '&mdash;');
 html += kv('down', n.down ? n.down.id : '&mdash;');
 html += kv('left', n.left ? n.left.id : '&mdash;');
 html += kv('right', n.right ? n.right.id : '&mdash;');
 html += '<div class="hint" style="margin-top:8px">head_axon (outgoing synapses)</div>';
 if (!n.head_axon) html += '<div class="hint">&mdash; none &mdash;</div>';
 for (let s = n.head_axon; s; s = s.next_synapse) html += `<div class="axonrow">&#8594; ${s.target_neuron.id}</div>`;
 box.innerHTML = html;
}

function renderSelectedSynInfo() {
 const box = document.getElementById('selSynInfo');
 const btn = document.getElementById('fuseBtn');
 if (!selectedSynapse || !mesh) { box.textContent = 'No synapse selected.'; btn.disabled = true; return; }
 box.innerHTML = `${selectedSynapse.sourceId} &#8594; ${selectedSynapse.synapse.target_neuron.id}`;
 btn.disabled = false;
}

function renderLog() {
 const list = document.getElementById('logList');
 const entries = mesh ? mesh.log : [];
 if (lastLoggedIndex > entries.length) lastLoggedIndex = 0;
 for (; lastLoggedIndex < entries.length; lastLoggedIndex++) {
 const e = entries[lastLoggedIndex];
 const row = document.createElement('div');
 row.className = `logrow tag-${e.tag}`;
 row.textContent = e.msg;
 list.appendChild(row);
 }
 if (entries.length === 0) list.innerHTML = '';
 list.parentElement.scrollTop = list.parentElement.scrollHeight;
}

function uiClearLog() { if (mesh) mesh.log = []; lastLoggedIndex = 0; renderLog(); }

// ------------------------------------------------------------------ actions --
function uiRender() {
 const errBox = document.getElementById('parseError');
 const infoBox = document.getElementById('thresholdInfo');
 errBox.textContent = '';
 selectedNeuronId = null; selectedSynapse = null; lastLoggedIndex = 0; prevSnapshot = new Map();
 try {
 const parsed = parseStructure(document.getElementById('structText').value);
 mesh = NeuroMesh.fromParsed(parsed);
 infoBox.textContent = parsed.format === 'list'
 ? `Section 5.2 format detected. Placement applied (Section 5.1) to seed the mesh; nothing else ran yet.`
 : 'Explicit per-slot format detected. No placement algorithm ran - every position is exactly what you typed.';
 document.getElementById('pruneThreshInput').value = parsed.pruneThreshold === null ? 1000000 : parsed.pruneThreshold;
 document.getElementById('fusionThreshInput').value = parsed.fusionThreshold === null ? 1000000 : parsed.fusionThreshold;
 setMeshOpsEnabled(true);
 render();
 } catch (e) {
 mesh = null;
 document.getElementById('mesh').innerHTML = '';
 infoBox.textContent = '';
 errBox.textContent = e.message;
 setMeshOpsEnabled(false); // Load/Random stay enabled - this is how you retry
 renderLog(); renderInspector(); renderSelectedSynInfo();
 }
}

// A short reminder, right in the log, that global rules are sitting out
// until "Apply global rules now" is clicked - so the mesh you're looking at
// is exactly what that one operation did, nothing more.
function noteRulesDeferred() {
 mesh._emit('Global rules (Section 7) not enforced yet - click "Apply global rules now" to check them.', 'setup');
}

function uiApplyThresholds() {
 if (!mesh) return;
 mesh.pruneThreshold = Number(document.getElementById('pruneThreshInput').value);
 mesh.fusionThreshold = Number(document.getElementById('fusionThreshInput').value);
 mesh._emit(`Thresholds updated: prune=${mesh.pruneThreshold}, fusion=${mesh.fusionThreshold}.`, 'setup');
 mesh.runRuleEngine();
 render();
}

function uiApplyRules() {
 if (!mesh) return;
 mesh.applyGlobalRules();
 render();
}

function uiRandom() {
 const N = Math.max(3, Math.min(6, parseInt(document.getElementById('rndN').value, 10) || 4));
 const layerCount = Math.max(1, parseInt(document.getElementById('rndLayers').value, 10) || 1);
 const fill = Math.max(0, Math.min(1, Number(document.getElementById('rndFill').value)));
 const seed = parseInt(document.getElementById('rndSeed').value, 10) || 1;
 document.getElementById('structText').value = randomStructureText(N, layerCount, fill, seed);
 uiRender();
}

function uiInsert() {
 if (!mesh) return;
 const id = parseInt(document.getElementById('insId').value, 10);
 const w = Number(document.getElementById('insW').value);
 mesh.insertNeuron(id, w);
 noteRulesDeferred();
 render();
}

function uiPrune() {
 if (!mesh) return;
 const id = parseInt(document.getElementById('pruneId').value, 10);
 mesh.pruneNeuron(id);
 noteRulesDeferred();
 render();
}

function uiFuseSelected() {
 if (!mesh || !selectedSynapse) return;
 const s = selectedSynapse.synapse;
 selectedSynapse = null;
 mesh.mergeNeurons(s);
 noteRulesDeferred();
 render();
}

document.getElementById('structText').value = SAMPLE;
uiRender();


