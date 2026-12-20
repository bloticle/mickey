"""Draw the GitHub progress banners from the audited linked byte counts."""
from pathlib import Path


def render(label, amount, size, color):
    if size <= 0 or not 0 <= amount <= size:
        raise ValueError(f'Invalid recovery count for {label}')
    ratio = amount / size
    return f'''<svg xmlns="http://www.w3.org/2000/svg" width="248" height="96" viewBox="0 0 248 96" role="img" aria-labelledby="title">
  <title id="title">{label} source recovery {ratio:.4%} ({amount:,} of {size:,} bytes)</title>
  <defs>
    <linearGradient id="ink" x2="1" y2="1">
      <stop stop-color="#203148"/>
      <stop offset="1" stop-color="#0b1120"/>
    </linearGradient>
    <clipPath id="track"><rect x="16" y="74" width="216" height="7" rx="3.5"/></clipPath>
  </defs>
  <rect width="248" height="96" rx="10" fill="url(#ink)"/>
  <g fill="{color}">
    <path d="M157 0H238Q248 0 248 10V54Q242 40 238 42T231 32Q230 21 211 20L217 18Q201 12 186 13L194 10L144 5L173 4Z"/>
    <circle cx="215" cy="27" r="3"/><circle cx="225" cy="42" r="2"/>
    <circle cx="202" cy="20" r="1.5"/><circle cx="233" cy="52" r="1"/>
  </g>
  <g font-family="Segoe UI, Helvetica, Arial, sans-serif" font-weight="700">
    <text x="16" y="26" font-size="13" letter-spacing="2" fill="#e8f1fa">{label}</text>
    <text x="14" y="62" font-size="35" fill="{color}">{ratio:.4%}</text>
  </g>
  <g clip-path="url(#track)">
    <rect x="16" y="74" width="216" height="7" fill="#41536b"/>
    <rect x="16" y="74" width="{216 * ratio:.5f}" height="7" fill="{color}"/>
  </g>
</svg>
'''


def write_banner(counts, manifest):
    total = sum(target['size'] for target in manifest.values())
    cards = {'progress': ('OVERALL', sum(counts.values()), total, '#ffcb58')}
    for name, amount in counts.items():
        if name.endswith('.rel'):
            cards['progress-rel'] = ('GAME REL', amount, manifest[name]['size'], '#4fdcff')
        else:
            cards['progress-dol'] = ('MAIN DOL', amount, manifest[name]['size'], '#a6ed6d')
    for slug, values in cards.items():
        Path(f'docs/{slug}.svg').write_text(render(*values), encoding='utf-8')
