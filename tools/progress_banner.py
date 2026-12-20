"""Render the README chart from the same verified byte counts as sections.md."""
from pathlib import Path


def write_banner(counts, manifest):
    total = sum(target['size'] for target in manifest.values())
    rows = [('Overall', sum(counts.values()), total, '#ffce67')]
    for name, amount in sorted(counts.items()):
        label, color = ('Game REL', '#5ce0ff') if name.endswith('.rel') else ('Main DOL', '#a4e872')
        rows.append((label, amount, manifest[name]['size'], color))

    summary = ', '.join(f'{label} {amount / size:.4%}' for label, amount, size, _ in rows)
    height = 70 + 48 * len(rows)
    svg = [f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 900 {height}" width="900" height="{height}" role="img" aria-labelledby="title desc">
  <title id="title">Disney Epic Mickey source recovery</title>
  <desc id="desc">{summary}. Only linked source bytes are counted.</desc>
  <defs>
    <linearGradient id="ink" x2="1" y2="1">
      <stop stop-color="#192f49"/>
      <stop offset="1" stop-color="#0c1324"/>
    </linearGradient>
  </defs>
  <rect width="900" height="{height}" rx="16" fill="url(#ink)"/>
  <g fill="#52d8ff" opacity=".13">
    <path d="M0 0H246Q178 8 140 12T65 22Q38 25 0 50Z"/>
    <circle cx="25" cy="41" r="4"/><circle cx="52" cy="32" r="2"/>
  </g>
  <g fill="#a4e872" opacity=".13" transform="translate(900 {height + 10}) rotate(180)">
    <path d="M0 0H212Q124 11 92 13T0 39Z"/>
    <circle cx="18" cy="42" r="4"/><circle cx="52" cy="25" r="2"/>
  </g>
  <g font-family="Segoe UI, Helvetica, Arial, sans-serif" fill="#f4f8ff">
    <g font-size="14" font-weight="700" letter-spacing="2" fill="#b9cce2">
      <text x="34" y="36">SOURCE RECOVERY</text>
      <text x="866" y="36" text-anchor="end">LINKED BYTES</text>
    </g>
    <path d="M34 50H866" stroke="#39516b"/>''']
    for i, (label, amount, size, color) in enumerate(rows):
        if not 0 <= amount <= size:
            raise ValueError(f'Invalid recovery count for {label}')
        ratio = amount / size
        svg.append(f'''    <g transform="translate(0 {81 + i * 48})">
      <text x="34" font-weight="700" font-size="20">{label}</text>
      <rect x="164" y="-13" width="338" height="12" rx="6" fill="#394960"/>
      <rect x="164" y="-13" width="{338 * ratio:.4f}" height="12" rx="6" fill="{color}"/>
      <g font-family="Consolas, monospace" text-anchor="end">
        <text x="626" font-size="21" font-weight="700" fill="{color}">{ratio:.4%}</text>
        <text x="866" font-size="16" fill="#d4e2f1">{amount:,} / {size:,}</text>
      </g>
    </g>''')
    svg += ['  </g>', '</svg>']
    Path('docs/progress.svg').write_text('\n'.join(svg) + '\n', encoding='utf-8')
