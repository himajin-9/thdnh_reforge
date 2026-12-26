"""Check registration arity and keep the review checklist in sync."""
from collections import Counter
import csv
import io
import sys

from inventory import HERE, VM_CONSTANTS, inventory
from scene import suite

registrations = inventory(include_vm_constants=True)
if missing := VM_CONSTANTS - registrations.keys():
    sys.exit(f"Missing VM constants: {sorted(missing)}")
funcs = {k: v for k, v in registrations.items() if k not in VM_CONSTANTS}
_, expected, covered = suite()
if covered - funcs.keys():
    sys.exit(f"Unknown functions: {covered - funcs.keys()}")
out = io.StringIO()
writer = csv.writer(out, lineterminator='\n')
writer.writerow(['function', 'table', 'argc', 'sample_test', 'callback', 'source'])
for name, (group, argc, callback, path, _, _) in sorted(funcs.items()):
    writer.writerow([name, group, argc, 'yes' if name in covered else 'no', callback, path])
report = HERE / 'coverage.csv'
if sys.argv[1:] == ['--update']:
    report.write_text(out.getvalue(), encoding='utf-8')
elif report.read_text(encoding='utf-8') != out.getvalue():
    sys.exit("Review registrations and run python build/windows/api/check.py --update")

# The tracking sheets also include three VM constants. Their line numbers and
# IDs refer to the baseline revision, so match by registration instead.
tracked = []
for path in (HERE.parents[2] / 'docs/verification/api').glob('*.csv'):
    with path.open(encoding='utf-8', newline='') as stream:
        rows = csv.reader(stream)
        next(rows)
        tracked.extend(tuple(row[1:5]) for row in rows)
current = Counter((k, str(v[1]), v[2], v[3]) for k, v in registrations.items())
baseline = Counter(tracked)
if baseline != current:
    sys.exit('Review docs/verification/api registrations against the source\n'
             f'Missing: {sorted((baseline - current).elements())}\n'
             f'Unexpected: {sorted((current - baseline).elements())}')
print(f'{len(funcs)} registrations and {len(current) - len(funcs)} VM constants checked, '
      f'{len(expected)} additional SampleA01 assertions defined')
