// Check relative links and heading anchors in Markdown. Run: node scripts/check-docs.mjs
// Paths are compared with git's file list, so wrong letter case fails on Windows too.
import {execFileSync} from 'node:child_process';
import {existsSync, readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import path from 'node:path';

const root = process.argv[2] ?? fileURLToPath(new URL('..', import.meta.url));
const files = execFileSync('git', ['ls-files', '-co', '--exclude-standard', '-z'], {cwd: root, encoding: 'utf8'})
  .split('\0').filter(f => f && existsSync(path.join(root, f)));
const known = new Set(['.']);
for (const file of files) {
  for (let p = file; p !== '.'; p = path.posix.dirname(p)) known.add(p);
}
// Blank out code, where links are only examples, but keep line numbers.
const blank = text => text.replace(/[^\n]/g, ' ');
function withoutFences(text) {
  let fence = '';
  return text.split('\n').map(line => {
    const mark = line.match(/^\s*(`{3,}|~{3,})(.*)$/);
    if (fence) {
      if (mark && mark[1][0] === fence[0] && mark[1].length >= fence.length && !mark[2].trim()) fence = '';
      return '';
    }
    if (mark) { fence = mark[1]; return ''; }
    return line;
  }).join('\n').replace(/<!--[\s\S]*?-->/g, blank);
}
function anchors(text) {
  const seen = new Map(), found = new Set();
  for (const [, title] of text.matchAll(/^ {0,3}#{1,6}[ \t]+(.+?)[ \t]*#*[ \t]*$/gm)) {
    const slug = title.replace(/!?\[([^\]]*)\]\([^)]*\)/g, '$1').replace(/<[^>]+>/g, '').trim().toLowerCase()
      .replace(/[^\p{L}\p{M}\p{N}\p{Pc}\- ]/gu, '').replaceAll(' ', '-');
    const n = seen.get(slug) ?? 0;
    seen.set(slug, n + 1);
    found.add(n ? `${slug}-${n}` : slug);
  }
  for (const [, id] of text.matchAll(/<[^>]+\b(?:id|name)="([^"]+)"/g)) found.add(id);
  return found;
}

const docs = new Map();
for (const file of files.filter(f => f.endsWith('.md'))) {
  docs.set(file, withoutFences(readFileSync(path.join(root, file), 'utf8').replaceAll('\r\n', '\n')));
}
const errors = [];
let checked = 0;
for (const [file, raw] of docs) {
  const text = raw.replace(/(`+)[^`\n][^\n]*?\1/g, blank);
  const links = [...text.matchAll(/\]\(\s*<?([^)\s>]+)>?(?:\s+"[^"]*")?\s*\)/g),
    ...text.matchAll(/^ {0,3}\[[^\]]+\]:\s*<?([^\s>]+)/gm),
    ...text.matchAll(/<(?:a|img)\b[^>]*\b(?:href|src)="([^"]+)"/g)];
  for (const link of links) {
    const target = link[1];
    if (/^([a-z][a-z0-9+.-]*:|\/\/)/i.test(target)) continue;
    ++checked;
    const line = text.slice(0, link.index).split('\n').length;
    const fail = why => errors.push(`${file}:${line}: ${target} (${why})`);
    const [name, hash] = target.split('#');
    const dest = name
      ? path.posix.join(path.posix.dirname(file), decodeURIComponent(name)).replace(/\/$/, '') : file;
    if (!known.has(dest)) fail('missing file');
    else if (hash && docs.has(dest) && !anchors(docs.get(dest)).has(decodeURIComponent(hash))) fail('missing heading');
  }
}
if (!docs.size) errors.push('No Markdown files found');
for (const error of errors) console.error(error);
console.log(`Checked ${checked} links in ${docs.size} files, ${errors.length} broken`);
process.exitCode = errors.length ? 1 : 0;
