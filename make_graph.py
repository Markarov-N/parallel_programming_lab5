import csv
from collections import defaultdict
import matplotlib.pyplot as plt

data = defaultdict(dict)
with open('results.csv') as f:
    for r in csv.DictReader(f):
        data[(int(r['view']), int(r['decomp']))][int(r['threads'])] = float(r['speedup'])

fig, axes = plt.subplots(1, 2, figsize=(14, 6))
for vi, view in enumerate((1, 2)):
    for decomp, style, label in ((0,'rs-','Block'), (1,'bo-','Interleave')):
        d = data[(view, decomp)]; ts = sorted(d)
        axes[vi].plot(ts, [d[t] for t in ts], style, lw=2, ms=7, label=label)
    d = data[(view,1)]; ts = sorted(d)
    axes[vi].plot(ts, ts, 'k--', lw=1, label='Ideal (linear)')
    axes[vi].axhline(2, color='gray', ls=':', lw=1, label='2 cores (ceiling)')
    axes[vi].set_title(f'View {view}')
    axes[vi].set_xlabel('Threads'); axes[vi].set_ylabel('Speedup S = T_serial/T_thread')
    axes[vi].legend(); axes[vi].grid(True, alpha=0.3)
fig.suptitle('Mandelbrot: speedup vs threads (Colab, 2 cores)')
plt.tight_layout(); plt.savefig('speedup.png', dpi=300); plt.show(); plt.close()

rows = list(csv.reader(open('thread_times.csv')))
d0 = {int(t):float(ms) for d,t,ms in rows if d=='0'}
d1 = {int(t):float(ms) for d,t,ms in rows if d=='1'}
threads = sorted(d0); x = range(len(threads))
plt.figure(figsize=(10,6))
plt.bar([i-0.2 for i in x],[d0[t] for t in threads],0.4,label='Block')
plt.bar([i+0.2 for i in x],[d1[t] for t in threads],0.4,label='Interleave')
plt.xticks(list(x), threads); plt.xlabel('Thread'); plt.ylabel('ms')
plt.title('Per-thread time (4 threads, view 2)')
plt.legend(); plt.grid(True, alpha=0.3, axis='y')
plt.tight_layout(); plt.savefig('thread_times.png', dpi=300); plt.show()
print("Сохранены: speedup.png, thread_times.png")
