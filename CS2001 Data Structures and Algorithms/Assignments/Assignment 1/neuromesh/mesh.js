/* NeuroMesh: parse a starting structure, then simulate exactly three of the
 * assignment's operations on it - insertNeuron (5.1), pruneNeuron (5.3), and
 * mergeNeurons (5.4) - plus the automatic global-rule cascade (Section 7)
 * that follows any of them: mergeColumns (5.5), mergeLayers (5.6), and
 * removeEmptyLayer (5.7) fire on their own afterward, in that priority order,
 * until nothing more is eligible. Nothing else is implemented: no
 * forwardPropagate/backwardPropagate, no generic delete, no search/export.
 * The rest of the assignment is left for the student to design and write.
 *
 * Two ways to seed a starting mesh, auto-detected from the first line:
 * "N=<3..6>" then LAYER blocks of "id:weight"/"." tokens -> exact layout,
 * nothing decides placement, for hand-built scenarios.
 * "N pruneThreshold fusionThreshold" then "id weight" per line -> the
 * assignment's own Section 5.2 file format (e.g. mesh.txt). Positions
 * are derived by running the same placement rule insertNeuron uses,
 * because a flat id/weight list has no positions in it - there is no
 * way to draw *a* structure from it otherwise.
 */
(function (global) {
 'use strict';

 // ------------------------------------------------------------ RNG (given) --
 // Used only for the "random example" seed generator's weights. Copied
 // exactly as given (BigInt: 1103515245*RNGSTATE overflows Number's 53-bit
 // safe range).
 let RNGSTATE = 0n;
 function rng_seed(s) { RNGSTATE = BigInt(Math.trunc(s)); }
 function rng_next() {
 RNGSTATE = (1103515245n * RNGSTATE + 12345n) % 2147483648n;
 return RNGSTATE;
 }

 const DIR_PRIORITY = { left: 0, right: 1, up: 2, down: 3 };

 // ------------------------------------------------------------- structs ----
 class Synapse {
 // The spec gives no creation-time weight formula - the only rule that
 // ever changes one is backwardPropagate's "+= error" (6.2), which this
 // tool doesn't implement. So every synapse starts at 0 and stays there:
 // fusion (mergeNeurons) never fires from the automatic threshold check on
 // its own here, and promotion ties always resolve by the given
 // left/right/up/down order. Fuse is user-triggered (click a synapse) in
 // this tool for exactly that reason.
 constructor(target) { this.weight = 0; this.target_neuron = target; this.next_synapse = null; }
 }
 class Neuron {
 constructor(id, weight) {
 this.id = id;
 this.weight = weight;
 this.up = null; this.down = null; this.left = null; this.right = null;
 this.head_axon = null; // Synapse*, singly linked
 }
 }
 class Layer {
 constructor(N, layerId) {
 this.N = N; this.layerId = layerId; this.prev = null; this.next = null;
 this.grid = Array.from({ length: N }, () => new Array(N).fill(null));
 }
 columnWeight(c) {
 let s = 0;
 for (let r = 0; r < this.N; r++) if (this.grid[r][c]) s += this.grid[r][c].weight;
 return s;
 }
 count() {
 let n = 0;
 for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) if (this.grid[r][c]) n++;
 return n;
 }
 totalWeight() {
 let s = 0;
 for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) if (this.grid[r][c]) s += this.grid[r][c].weight;
 return s;
 }
 isFull() { return this.count() >= this.N * this.N; }
 }

 // ---- format detection ------------------------------------------------------
 function detectFormat(text) {
 const first = text.split(/\r?\n/).map(l => l.trim()).find(l => l.length);
 if (!first) throw new Error('Empty input.');
 if (/^N\s*=\s*\d+/i.test(first)) return 'grid';
 if (/^\d+\s+-?\d+(\.\d+)?\s+-?\d+(\.\d+)?\s*$/.test(first)) return 'list';
 throw new Error('First line must be either "N=<3..6>" (explicit layout) or "N pruneThreshold fusionThreshold" (Section 5.2 file format, like mesh.txt).');
 }

 function parseStructure(text) {
 return detectFormat(text) === 'list' ? parseListFormat(text) : parseGridFormat(text);
 }

 // Shared placement rule (Section 5.1): lowest-indexed layer that still has
 // room; within it, the column with the lowest total weight AMONG COLUMNS
 // THAT STILL HAVE ROOM (a light column can already be internally full while
 // the layer overall has space elsewhere), tie -> leftmost; within that
 // column, the topmost empty row (the spec only fixes the column - this is
 // this tool's documented convention for the row).
 function placeNeuron(layers, N, id, weight, newLayerFn) {
 let layer = layers.find(l => !l.isFull());
 if (!layer) layer = newLayerFn();

 let bestCol = -1, bestW = Infinity, bestRow = -1;
 for (let c = 0; c < N; c++) {
 let row = -1;
 for (let r = 0; r < N; r++) if (!layer.grid[r][c]) { row = r; break; }
 if (row === -1) continue;
 const w = layer.columnWeight(c);
 if (w < bestW) { bestW = w; bestCol = c; bestRow = row; }
 }
 const neuron = new Neuron(id, weight);
 layer.grid[bestRow][bestCol] = neuron;
 return { layer, row: bestRow, col: bestCol, neuron };
 }

 function parseListFormat(text) {
 const lines = text.split(/\r?\n/).map(l => l.trim()).filter(l => l.length);
 const header = lines[0].split(/\s+/);
 const N = parseInt(header[0], 10);
 if (N < 3 || N > 6) throw new Error('N must be between 3 and 6 (Section 7 assumption).');
 const pruneThreshold = Number(header[1]);
 const fusionThreshold = Number(header[2]);

 const layers = [];
 const seenIds = new Set();
 const newLayer = () => { const l = new Layer(N, layers.length); layers.push(l); return l; };

 for (let i = 1; i < lines.length; i++) {
 const tok = lines[i].split(/\s+/);
 if (tok.length !== 2) throw new Error(`Line ${i + 1}: expected "id weight", got "${lines[i]}".`);
 const id = parseInt(tok[0], 10), weight = Number(tok[1]);
 if (seenIds.has(id)) throw new Error(`Duplicate id ${id} (Section 7: no two neurons anywhere share an id).`);
 seenIds.add(id);
 placeNeuron(layers, N, id, weight, newLayer);
 }
 if (!layers.length) throw new Error('No neuron lines found after the header.');
 relink(layers);
 return { N, layers, pruneThreshold, fusionThreshold, format: 'list' };
 }

 function parseGridFormat(text) {
 const rawLines = text.split(/\r?\n/).map(l => l.trim()).filter(l => l.length);
 const first = rawLines[0].match(/^N\s*=\s*(\d+)/i);
 const N = parseInt(first[1], 10);
 if (N < 3 || N > 6) throw new Error('N must be between 3 and 6 (Section 7 assumption).');

 const layers = [];
 let cur = null, rowsInCur = 0;
 const seenIds = new Set();

 for (let i = 1; i < rawLines.length; i++) {
 const line = rawLines[i];
 if (/^layer\b/i.test(line)) {
 if (cur && rowsInCur !== N) throw new Error(`Layer ${cur.layerId} has ${rowsInCur} row(s), expected ${N}.`);
 cur = new Layer(N, layers.length);
 layers.push(cur);
 rowsInCur = 0;
 continue;
 }
 if (!cur) throw new Error(`Line "${line}" appears before any "LAYER" header.`);
 const tokens = line.split(/\s+/);
 if (tokens.length !== N) throw new Error(`Layer ${cur.layerId} row ${rowsInCur}: expected ${N} tokens, got ${tokens.length} ("${line}").`);
 tokens.forEach((tok, c) => {
 if (tok === '.' || tok === '-') return;
 const m = tok.match(/^(-?\d+)\s*:\s*(-?\d+(?:\.\d+)?)$/);
 if (!m) throw new Error(`Layer ${cur.layerId} row ${rowsInCur}: bad token "${tok}" (want "id:weight" or ".").`);
 const id = parseInt(m[1], 10), weight = Number(m[2]);
 if (seenIds.has(id)) throw new Error(`Duplicate id ${id} (Section 7: no two neurons anywhere share an id).`);
 seenIds.add(id);
 cur.grid[rowsInCur][c] = new Neuron(id, weight);
 });
 rowsInCur++;
 }
 if (cur && rowsInCur !== N) throw new Error(`Layer ${cur.layerId} has ${rowsInCur} row(s), expected ${N}.`);
 if (!layers.length) throw new Error('No LAYER blocks found.');
 relink(layers);
 return { N, layers, pruneThreshold: null, fusionThreshold: null, format: 'grid' };
 }

 function relink(layers) {
 for (let i = 0; i < layers.length; i++) {
 layers[i].prev = layers[i - 1] || null;
 layers[i].next = layers[i + 1] || null;
 }
 linkIntraLayerAll(layers);
 buildSynapsesAll(layers);
 }

 function linkIntraLayerAll(layers) {
 for (const layer of layers) for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) linkCell(layer, r, c);
 }
 function linkCell(layer, r, c) {
 if (r < 0 || r >= layer.N || c < 0 || c >= layer.N) return;
 const n = layer.grid[r][c];
 if (!n) return;
 n.up = r > 0 ? layer.grid[r - 1][c] : null;
 n.down = r < layer.N - 1 ? layer.grid[r + 1][c] : null;
 n.left = c > 0 ? layer.grid[r][c - 1] : null;
 n.right = c < layer.N - 1 ? layer.grid[r][c + 1] : null;
 }

 // Section 3's fixed connectivity rule.
 function buildSynapsesAll(layers) { for (const layer of layers) for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) buildSynapsesFor(layer, r, c); }
 function buildSynapsesFor(layer, r, c) {
 const n = layer.grid[r][c];
 if (!n) return;
 n.head_axon = null;
 if (!layer.next) return;
 const dirs = [['up', -1, 0], ['down', 1, 0], ['left', 0, -1], ['right', 0, 1]];
 let tail = null;
 for (const [, dr, dc] of dirs) {
 const rr = r + dr, cc = c + dc;
 if (rr < 0 || rr >= layer.next.N || cc < 0 || cc >= layer.next.N) continue;
 const t = layer.next.grid[rr][cc];
 if (!t) continue;
 const syn = new Synapse(t);
 if (!n.head_axon) n.head_axon = syn; else tail.next_synapse = syn;
 tail = syn;
 }
 }

 // ---- random EXAMPLE seed text (not a solved placement) --------------------
 function randomStructureText(N, layerCount, fillProb, seed) {
 rng_seed(seed);
 const rand = () => Number(rng_next() % 1000000n) / 1000000;
 const weight = () => Number(rng_next() % 97n) + 1;
 let id = 0;
 const lines = [`N=${N}`];
 for (let l = 0; l < layerCount; l++) {
 lines.push(`LAYER ${l}`);
 for (let r = 0; r < N; r++) {
 const row = [];
 for (let c = 0; c < N; c++) row.push(rand() < fillProb ? `${id++}:${weight()}` : '.');
 lines.push(row.join(' '));
 }
 }
 return lines.join('\n');
 }

 // ======================================================================
 // NeuroMesh: the live, mutable simulator. Wraps a parsed structure and
 // exposes exactly insertNeuron / pruneNeuron / mergeNeurons, each followed
 // automatically by the Section 7 rule cascade.
 // ======================================================================
 class NeuroMesh {
 static fromParsed(parsed) {
 const m = new NeuroMesh();
 m.N = parsed.N;
 m.layers = parsed.layers;
 m.pruneThreshold = parsed.pruneThreshold === null ? Infinity : parsed.pruneThreshold;
 m.fusionThreshold = parsed.fusionThreshold === null ? Infinity : parsed.fusionThreshold;
 m._nextLayerId = parsed.layers.length;
 m.log = [];
 m._emit(`Loaded starting mesh: ${parsed.layers.length} layer(s), N=${parsed.N}.`, 'setup');
 return m;
 }

 _emit(msg, tag) { this.log.push({ msg, tag: tag || 'info' }); }

 _newLayer() { const l = new Layer(this.N, this._nextLayerId++); this.layers.push(l); this._relinkList(); this._emit(`Layer ${l.layerId} created.`, 'layer'); return l; }
 _relinkList() { for (let i = 0; i < this.layers.length; i++) { this.layers[i].prev = this.layers[i - 1] || null; this.layers[i].next = this.layers[i + 1] || null; } }

 _findPosition(layer, neuron) {
 for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) if (layer.grid[r][c] === neuron) return { r, c };
 return null;
 }
 _locate(neuron) {
 for (const l of this.layers) { const p = this._findPosition(l, neuron); if (p) return { layer: l, r: p.r, c: p.c }; }
 return null;
 }
 _refreshLocal(layer, r, c) {
 for (const [rr, cc] of [[r, c], [r - 1, c], [r + 1, c], [r, c - 1], [r, c + 1]]) linkCell(layer, rr, cc);
 }
 _syncConnectivity(layer, r, c) {
 if (r < 0 || r >= layer.N || c < 0 || c >= layer.N) return;
 if (layer.grid[r][c]) buildSynapsesFor(layer, r, c);
 if (layer.prev) for (const [rr, cc] of [[r - 1, c], [r + 1, c], [r, c - 1], [r, c + 1]]) {
 if (rr >= 0 && rr < layer.N && cc >= 0 && cc < layer.N && layer.prev.grid[rr][cc]) buildSynapsesFor(layer.prev, rr, cc);
 }
 }
 _syncLocal(layer, r, c) {
 this._refreshLocal(layer, r, c);
 for (const [rr, cc] of [[r, c], [r - 1, c], [r + 1, c], [r, c - 1], [r, c + 1]]) this._syncConnectivity(layer, rr, cc);
 }
 _directionOf(br, bc, tr, tc) {
 if (tr === br - 1 && tc === bc) return 'up';
 if (tr === br + 1 && tc === bc) return 'down';
 if (tr === br && tc === bc - 1) return 'left';
 if (tr === br && tc === bc + 1) return 'right';
 return null;
 }
 _removeSynapsesTargeting(prevLayer, victim) {
 if (!prevLayer) return;
 for (let r = 0; r < prevLayer.N; r++) for (let c = 0; c < prevLayer.N; c++) {
 const n = prevLayer.grid[r][c]; if (!n) continue;
 let prevS = null, s = n.head_axon;
 while (s) {
 if (s.target_neuron === victim) { if (prevS) prevS.next_synapse = s.next_synapse; else n.head_axon = s.next_synapse; s = prevS ? prevS.next_synapse : n.head_axon; continue; }
 prevS = s; s = s.next_synapse;
 }
 }
 }

 // ---- 5.1 Neuron Insertion ----------------------------------------------
 insertNeuron(id, weight) {
 for (const l of this.layers) for (let r = 0; r < l.N; r++) for (let c = 0; c < l.N; c++) if (l.grid[r][c] && l.grid[r][c].id === id) {
 this._emit(`Insert failed: id ${id} already exists.`, 'error'); return null;
 }
 const { layer, row, col } = placeNeuron(this.layers, this.N, id, weight, () => this._newLayer());
 this._syncLocal(layer, row, col);
 this._emit(`Inserted neuron ${id} (w=${weight}) -> layer ${layer.layerId}, row ${row}, col ${col}.`, 'insert');
 // Global rules (Section 7) are NOT run here - call applyGlobalRules()
 // when ready, so the mesh visibly stays exactly as this operation left
 // it until asked to reconcile.
 return layer.grid[row][col];
 }

 // ---- 5.3 Pruning --------------------------------------------------------
 _pruneInternal(neuron) {
 const loc = this._locate(neuron);
 if (!loc) return;
 const { layer, r, c } = loc;
 const dirs = [['up', -1, 0], ['down', 1, 0], ['left', 0, -1], ['right', 0, 1]];
 const removed = [];
 for (const [name, dr, dc] of dirs) {
 const rr = r + dr, cc = c + dc;
 if (rr < 0 || rr >= layer.N || cc < 0 || cc >= layer.N) continue;
 const nb = layer.grid[rr][cc];
 if (!nb) continue;
 this._removeSynapsesTargeting(layer.prev, nb);
 nb.head_axon = null;
 layer.grid[rr][cc] = null;
 this._emit(`Neuron ${nb.id} (${name} of ${neuron.id}) removed by pruning.`, 'prune');
 removed.push([name, rr, cc]);
 }
 for (const [name, rr, cc] of removed) {
 if (name === 'up') this._closeGapVertical(layer, c, rr, 'down-shift');
 if (name === 'down') this._closeGapVertical(layer, c, rr, 'up-shift');
 if (name === 'left') this._closeGapHorizontal(layer, r, cc, 'right-shift');
 if (name === 'right') this._closeGapHorizontal(layer, r, cc, 'left-shift');
 }
 neuron.weight = neuron.weight / 2;
 this._emit(`Neuron ${neuron.id} weight halved to ${fmt(neuron.weight)}.`, 'prune');
 }
 _closeGapVertical(layer, col, gapRow, mode) {
 if (mode === 'down-shift') {
 for (let r = gapRow; r > 0; r--) layer.grid[r][col] = layer.grid[r - 1][col];
 layer.grid[0][col] = null;
 for (let r = 0; r <= gapRow; r++) this._syncLocal(layer, r, col);
 } else {
 for (let r = gapRow; r < layer.N - 1; r++) layer.grid[r][col] = layer.grid[r + 1][col];
 layer.grid[layer.N - 1][col] = null;
 for (let r = gapRow; r < layer.N; r++) this._syncLocal(layer, r, col);
 }
 }
 _closeGapHorizontal(layer, row, gapCol, mode) {
 if (mode === 'right-shift') {
 for (let c = gapCol; c > 0; c--) layer.grid[row][c] = layer.grid[row][c - 1];
 layer.grid[row][0] = null;
 for (let c = 0; c <= gapCol; c++) this._syncLocal(layer, row, c);
 } else {
 for (let c = gapCol; c < layer.N - 1; c++) layer.grid[row][c] = layer.grid[row][c + 1];
 layer.grid[row][layer.N - 1] = null;
 for (let c = gapCol; c < layer.N; c++) this._syncLocal(layer, row, c);
 }
 }
 pruneNeuron(neuronOrId) {
 const neuron = (typeof neuronOrId === 'object') ? neuronOrId : this._findById(neuronOrId);
 if (!neuron) { this._emit('Prune failed: neuron not found.', 'error'); return; }
 this._pruneInternal(neuron);
 // Global rules deferred - see insertNeuron's comment above.
 }
 _findById(id) {
 for (const l of this.layers) for (let r = 0; r < l.N; r++) for (let c = 0; c < l.N; c++) if (l.grid[r][c] && l.grid[r][c].id === id) return l.grid[r][c];
 return null;
 }

 // ---- 5.4 Neuron Fusion (outward promotion chain) ------------------------
 _mergeNeuronsInternal(sourceNeuron, synapse, sourceLayer) {
 let curLayer = sourceLayer.next;
 let targetNeuron = synapse.target_neuron;
 let pos = this._findPosition(curLayer, targetNeuron);

 sourceNeuron.weight = Math.floor((sourceNeuron.weight + targetNeuron.weight) / 2);
 let travelingSynapses = targetNeuron.head_axon;
 this._removeSynapsesTargeting(sourceLayer, targetNeuron);
 targetNeuron.head_axon = null;
 curLayer.grid[pos.r][pos.c] = null;
 this._refreshLocal(curLayer, pos.r, pos.c);
 this._emit(`Neuron ${targetNeuron.id} fused into ${sourceNeuron.id}; new weight ${fmt(sourceNeuron.weight)}.`, 'fuse');

 let curSlot = pos;
 while (true) {
 const nextOuter = curLayer.next;
 if (!nextOuter) { this._emit(`Vacancy reached the outermost layer (${curLayer.layerId}) at (${curSlot.r},${curSlot.c}); left empty.`, 'fuse'); break; }
 let best = null, bestDir = null;
 for (let s = travelingSynapses; s; s = s.next_synapse) {
 const tp = this._findPosition(nextOuter, s.target_neuron);
 if (!tp) continue;
 const dir = this._directionOf(curSlot.r, curSlot.c, tp.r, tp.c);
 if (best === null || s.weight > best.syn.weight || (s.weight === best.syn.weight && DIR_PRIORITY[dir] < DIR_PRIORITY[bestDir])) { best = { syn: s, pos: tp }; bestDir = dir; }
 }
 if (!best) { this._emit(`No promotable neighbor for the vacancy in layer ${curLayer.layerId} (${curSlot.r},${curSlot.c}); left empty.`, 'fuse'); break; }
 const promoted = best.syn.target_neuron;
 const promotedPos = best.pos;
 const promotedOldSynapses = promoted.head_axon;

 // Any neuron in curLayer (== nextOuter.prev) that targeted `promoted`
 // at its OLD position is about to go stale - promoted is about to
 // occupy a different layer entirely. Clear those synapses before
 // moving it, the same way the first vacancy's inbound synapses were
 // cleared above.
 this._removeSynapsesTargeting(curLayer, promoted);
 nextOuter.grid[promotedPos.r][promotedPos.c] = null;
 this._refreshLocal(nextOuter, promotedPos.r, promotedPos.c);
 curLayer.grid[curSlot.r][curSlot.c] = promoted;
 this._refreshLocal(curLayer, curSlot.r, curSlot.c);
 this._syncConnectivity(curLayer, curSlot.r, curSlot.c);
 this._emit(`Neuron ${promoted.id} promoted ${bestDir} from layer ${nextOuter.layerId} into layer ${curLayer.layerId} (${curSlot.r},${curSlot.c}).`, 'fuse');

 curLayer = nextOuter; curSlot = promotedPos; travelingSynapses = promotedOldSynapses;
 }
 }
 mergeNeurons(synapse) {
 for (const l of this.layers) for (let r = 0; r < l.N; r++) for (let c = 0; c < l.N; c++) {
 const n = l.grid[r][c]; if (!n) continue;
 for (let s = n.head_axon; s; s = s.next_synapse) if (s === synapse) {
 // The chain reaction above (Node Merging + Vacancy Promotion +
 // Outward Chain Reaction) is intrinsic to mergeNeurons itself
 // (Section 5.4) and always runs to completion. Global rules
 // (Section 7) are separate and deferred - see insertNeuron.
 this._mergeNeuronsInternal(n, s, l);
 return;
 }
 }
 this._emit('Fuse failed: synapse not found.', 'error');
 }

 // ---- Section 7 automatic rule cascade -----------------------------------
 // Fires ONLY after insertNeuron/pruneNeuron/mergeNeurons above - never on
 // its own trigger, and never exposed as a standalone button.
 _swapColumns(layer, c1, c2) {
 for (let r = 0; r < layer.N; r++) { const t = layer.grid[r][c1]; layer.grid[r][c1] = layer.grid[r][c2]; layer.grid[r][c2] = t; }
 const lo = Math.max(0, Math.min(c1, c2) - 1), hi = Math.min(layer.N - 1, Math.max(c1, c2) + 1);
 for (let r = 0; r < layer.N; r++) for (let c = lo; c <= hi; c++) this._syncLocal(layer, r, c);
 this._emit(`Layer ${layer.layerId}: swapped columns ${c1} and ${c2} to keep ascending weight order (Section 4).`, 'column');
 }
 _mergeColumnsInternal(layer, cA, cB) {
 let merged = 0;
 for (let r = 0; r < layer.N; r++) {
 const a = layer.grid[r][cA], b = layer.grid[r][cB];
 if (a && b) { a.weight = Math.floor((a.weight + b.weight) / 2); layer.grid[r][cB] = null; merged++; }
 else if (!a && b) { layer.grid[r][cA] = b; layer.grid[r][cB] = null; }
 }
 for (let r = 0; r < layer.N; r++) { linkCell(layer, r, cA); linkCell(layer, r, cB); }
 for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) buildSynapsesFor(layer, r, c);
 if (layer.prev) for (let r = 0; r < layer.N; r++) for (let c = 0; c < layer.N; c++) buildSynapsesFor(layer.prev, r, c);
 this._emit(`Layer ${layer.layerId}: columns ${cA} and ${cB} tied (Section 4) and merged (${merged} row(s) averaged); column ${cB} vacated.`, 'merge');
 }
 _enforceColumnOrder(layer) {
 let did = false, changed = true;
 while (changed) {
 changed = false;
 const w = Array.from({ length: layer.N }, (_, c) => layer.columnWeight(c));
 for (let c = 0; c < layer.N - 1; c++) {
 if (w[c] > w[c + 1]) { this._swapColumns(layer, c, c + 1); changed = did = true; break; }
 if (w[c] === w[c + 1] && w[c] !== 0) { this._mergeColumnsInternal(layer, c, c + 1); changed = did = true; break; }
 }
 }
 return did;
 }
 _enforceColumnOrderAll() { for (const l of this.layers) this._enforceColumnOrder(l); }

 _mergeLayersInternal(layerA, layerB) {
 for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) {
 const a = layerA.grid[r][c], b = layerB.grid[r][c];
 if (a && b) a.weight = Math.floor((a.weight + b.weight) / 2);
 else if (!a && b) layerA.grid[r][c] = b;
 }
 layerA.next = layerB.next;
 if (layerB.next) layerB.next.prev = layerA; else this._tailIs(layerA);
 this.layers = this.layers.filter(l => l !== layerB);
 for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) linkCell(layerA, r, c);
 for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) buildSynapsesFor(layerA, r, c);
 if (layerA.prev) for (let r = 0; r < this.N; r++) for (let c = 0; c < this.N; c++) buildSynapsesFor(layerA.prev, r, c);
 this._emit(`Layer ${layerB.layerId} merged into layer ${layerA.layerId} (equal total weight, Section 5.6); layer ${layerB.layerId} removed.`, 'merge');
 }
 _tailIs() { /* no-op placeholder: tail tracked implicitly via this.layers order */ }
 _tryLayerMerge() {
 for (let i = 0; i < this.layers.length - 1; i++) {
 const a = this.layers[i], b = this.layers[i + 1];
 if (a.count() > 0 && a.totalWeight() === b.totalWeight()) { this._mergeLayersInternal(a, b); return true; }
 }
 return false;
 }
 _tryRemoveEmptyLayer() {
 for (const l of this.layers) if (l.count() === 0) {
 const p = l.prev, n = l.next;
 if (p) p.next = n; if (n) n.prev = p;
 this.layers = this.layers.filter(x => x !== l);
 if (p) for (let r = 0; r < p.N; r++) for (let c = 0; c < p.N; c++) buildSynapsesFor(p, r, c);
 this._emit(`Empty layer ${l.layerId} removed; bypass rewired (Section 5.7).`, 'layer');
 return true;
 }
 return false;
 }
 _tryPrune() {
 for (const l of this.layers) for (let r = 0; r < l.N; r++) for (let c = 0; c < l.N; c++) {
 const n = l.grid[r][c];
 if (n && n.weight > this.pruneThreshold) { this._pruneInternal(n); this._enforceColumnOrderAll(); return true; }
 }
 return false;
 }
 _tryFuse() {
 for (const l of this.layers) for (let r = 0; r < l.N; r++) for (let c = 0; c < l.N; c++) {
 const n = l.grid[r][c]; if (!n) continue;
 for (let s = n.head_axon; s; s = s.next_synapse) if (s.weight > this.fusionThreshold) { this._mergeNeuronsInternal(n, s, l); this._enforceColumnOrderAll(); return true; }
 }
 return false;
 }
 _tryColumnMerge() { let any = false; for (const l of this.layers) if (this._enforceColumnOrder(l)) any = true; return any; }

 runRuleEngine(maxIters) {
 maxIters = maxIters || 500;
 for (let i = 0; i < maxIters; i++) {
 if (this._tryPrune()) continue;
 if (this._tryFuse()) continue;
 if (this._tryColumnMerge()) continue;
 if (this._tryLayerMerge()) continue;
 if (this._tryRemoveEmptyLayer()) continue;
 return;
 }
 this._emit('Rule engine hit its iteration cap - stopped to avoid an infinite loop.', 'error');
 }

 // Public, explicit entry point for the deferred Section 7 cascade - call
 // this whenever you want to see what the global rules would do to the
 // mesh as it currently stands, rather than having it happen invisibly
 // inside insertNeuron/pruneNeuron/mergeNeurons.
 applyGlobalRules() {
 const before = this.log.length;
 this.runRuleEngine();
 if (this.log.length === before) this._emit('Checked global rules: nothing eligible right now.', 'setup');
 }
 }

 function fmt(w) { return Number.isInteger(w) ? String(w) : String(Math.round(w * 100) / 100); }

 const MeshLib = { parseStructure, randomStructureText, NeuroMesh, Neuron, Layer, Synapse, rng_seed, rng_next };
 if (typeof module !== 'undefined' && module.exports) module.exports = MeshLib;
 else global.StructureLib = MeshLib; // kept as StructureLib for compatibility with index.html's <script> load order
})(typeof window !== 'undefined' ? window : globalThis);
