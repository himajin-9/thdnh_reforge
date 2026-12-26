"""Summarize one local play-1 session using only the Python standard library."""
from array import array
from collections import defaultdict
from contextlib import ExitStack
from pathlib import Path
from statistics import median
import argparse
import csv
import heapq
import math
import re

PHASES = 'work init scripts objects collision render_cpu present'.split()
TIMES = ['active', 'interval', 'wait', 'previous_output', *PHASES]
SCENES = set('startup title menu package load play pause retry exit inactive device_lost shutdown'.split())
REQUIRED = set(TIMES + 'frame scene update render work_id attempt attempt_before stage stage_frame replay target_fps closing_stage'.split())


def fields(path):
    return dict(line.split('=', 1) for line in path.read_text(encoding='utf-8-sig').splitlines() if '=' in line)


def rows(path, required, label, issues):
    if not path.exists():
        issues.add(label + ' missing')
        return
    last = 0
    with path.open(encoding='utf-8-sig', newline='') as f:
        reader = csv.DictReader(f, strict=True)
        if not required.issubset(reader.fieldnames or []):
            issues.add(label + ' header')
            return
        try:
            for row in reader:
                try:
                    if None in row or None in row.values():
                        raise ValueError
                    for k in row.keys() - {'scene', 'event', 'api'}:
                        row[k] = int(row[k])
                        if not -2**63 <= row[k] < 2**63:
                            raise ValueError
                    n = row['frame']
                    if n < 1 or n < last:
                        raise ValueError
                    if label == 'frames':
                        if n == last or row['scene'] not in SCENES or min(row[k] for k in TIMES if k != 'interval') < 0:
                            raise ValueError
                        if n != last + 1 or (row['interval'] <= 0 and n > 1):
                            issues.add('frame gap or invalid interval')
                        if sum(row[k] for k in PHASES) > row['active']:
                            issues.add('phase sum exceeds active')
                    elif label == 'api':
                        if not re.fullmatch('[A-Za-z0-9_]{1,95}', row['api']) or row['calls'] <= 0 or not (
                                0 <= row['max_self'] <= row['self'] <= row['inclusive']):
                            raise ValueError
                    elif not re.fullmatch('[a-z_]+', row['event']) or row['calls'] <= 0 or not (
                            0 <= row['max_inclusive'] <= row['inclusive']):
                        raise ValueError
                    last = n
                    yield row
                except (ValueError, KeyError):
                    issues.add(label + ' invalid row')
        except csv.Error:
            issues.add(label + ' broken CSV')


class Stats:
    def __init__(self):
        self.values = {k: array('q') for k in TIMES}
        self.updates = self.renders = self.budgeted = self.active_over = self.interval_over = 0

    def add(self, r, connected, over, late):
        for key in TIMES:
            if key != 'interval' or connected:
                self.values[key].append(r[key])
        if connected:
            self.updates += bool(r['update'])
            self.renders += bool(r['render'])
        if over is not None:
            self.budgeted += 1
            self.active_over += over
        if late is not None:
            self.interval_over += late

    def summary(self, hz):
        v = self.values['interval']
        seconds = sum(v) / hz
        slow = heapq.nlargest(math.ceil(len(v) / 100), v)
        result = [len(self.values['active']), len(v), self.updates / seconds if seconds else '',
                  self.renders / seconds if seconds else '', hz * len(slow) / sum(slow) if slow else '',
                  self.budgeted, self.active_over, self.active_over / self.budgeted if self.budgeted else '',
                  self.interval_over]
        for values in self.values.values():
            if not values:
                result.extend([''] * 5)
                continue
            x = sorted(values)
            result.extend(t * 1000 / hz for t in (sum(x)/len(x), median(x), x[math.ceil(.95*len(x))-1],
                                                x[math.ceil(.99*len(x))-1], x[-1]))
        return result


def api_report(root, state, hz, frames, wanted, output, issues):
    columns = ['frame','api','calls','self','max_self','inclusive','peak_vm_line']
    data = rows(root / 'api.csv', set(columns), 'api', issues)
    context = output('api-context.csv', ['frame','scene','attempt','api','calls','self_ms',
                                         'max_self_ms','inclusive_ms','peak_vm_line'])
    summary = output('api-summary.csv', ['scope','api','calls','self_ms','max_self_ms',
                                         'inclusive_ms','peak_frame','peak_vm_line'])
    totals = defaultdict(lambda: [0,0,-1,0,None,None])
    count = 0
    last_api_frame = None
    play_frames = play_with_api = over = over_with_api = 0
    item = next(data, None)
    for r in frames():
        n = r['frame']
        seen = set()
        spent = 0
        while item and item['frame'] <= n:
            count += 1
            name = item['api']
            if item['frame'] != n or name in seen:
                issues.add('duplicate or unmatched API')
            else:
                last_api_frame = n
                seen.add(name)
                spent += item['self']
                if name == '_other':
                    issues.add('API table overflow or unrecognized name')
                for scope in ('all',r['scene']):
                    t = totals[scope,name]
                    t[0] += item['calls']
                    t[1] += item['self']
                    t[3] += item['inclusive']
                    if item['max_self'] > t[2]:
                        t[2], t[4], t[5] = item['max_self'], n, item['peak_vm_line']
                if n in wanted:
                    context.writerow([n,r['scene'],r['attempt'],name,item['calls'],item['self']*1000/hz,
                                      item['max_self']*1000/hz,item['inclusive']*1000/hz,item['peak_vm_line']])
            item = next(data, None)
        if r['scene'] == 'play' and r['update'] and r['target_fps'] > 0:
            play_frames += 1
            play_with_api += bool(seen)
            if r['active'] * r['target_fps'] > hz:
                over += 1
                over_with_api += bool(seen)
        if spent > r['active']:
            issues.add('API self time exceeds active')
    if item or str(count) != state.get('api_rows') or state.get('api_dropped') != '0':
        issues.add('API row count mismatch or omissions')
    ranked = sorted(totals.items(), key=lambda pair: (pair[0][0], -pair[1][1]))
    for key, (calls, own, peak, inclusive, frame, line) in ranked:
        summary.writerow([*key,calls,own*1000/hz,peak*1000/hz,inclusive*1000/hz,frame,line])
    coverage = [
        f'- フレームに対応した最後のAPI記録は frame {last_api_frame}。' if last_api_frame is not None
        else '- フレームに対応したAPI記録はありません。',
        f'- API記録があるプレイ更新は {play_frames} 回中 {play_with_api} 回、処理予算超過時は {over} 回中 {over_with_api} 回。',
        '- API記録のない更新には呼び出しのない場合も含みます。記録があっても全呼び出しの保存は保証されません。',
    ]
    if state.get('api_dropped') != '0':
        reason = 'API詳細に欠落があります。' if state.get('api_dropped', '').isdigit() else 'API詳細の保存状態が不明です。'
        coverage.append(f'- {reason}集計は記録された範囲に限ります。')
    return coverage, [f'- {name} は {values[0]} 回、自己時間合計 {values[1]*1000/hz:.3f} ms。'
            for (scope,name),values in ranked if scope == 'play' and name not in ('_vm','_other')][:10]


def analyze(root, dest, top=20):
    settings = fields(root / 'settings.txt')
    hz = int(settings['qpc_hz'])
    if settings['schema'] != 'play-1' or hz <= 0:
        raise ValueError('Expected play-1 with positive qpc_hz')
    issues = set()
    status = root / 'status.txt'
    state = fields(status) if status.exists() else {}
    if not status.exists() or status.read_text().splitlines()[:1] != ['complete'] or state.get('dropped') != '0':
        issues.add('session not complete or dropped frames')
    stats = defaultdict(Stats)
    hot = defaultdict(list)
    count = 0
    previous = None
    streak = None
    dest.mkdir()
    with ExitStack() as stack:
        def output(name, header):
            file = stack.enter_context((dest / name).open('w', newline='', encoding='utf-8-sig'))
            writer = csv.writer(file)
            writer.writerow(header)
            return writer

        spans = output('spans.csv', ['kind', 'scene', 'attempt', 'start', 'end', 'frames', 'max_ms'])
        def finish():
            if streak:
                start, end, peak, scene, attempt = streak
                spans.writerow(['single' if start == end else 'continuous', scene, attempt, start, end,
                                end-start+1, peak*1000/hz])

        def frames():
            return rows(root / 'frames.csv', REQUIRED, 'frames', issues)

        for r in frames():
            count += 1
            n = r['frame']
            scene = r['scene']
            key = (r['work_id'], r['attempt'], r['stage'], r['replay'], scene)
            adjacent = previous is not None and n == previous[0]+1 and r['interval'] > 0
            same = adjacent and key == previous[1]
            rate = r['target_fps']
            over = r['active']*rate > hz if r['update'] and rate > 0 else None
            late = r['interval']*rate > hz if same and over is not None else None
            stats['all'].add(r, adjacent, over, late)
            stats[scene].add(r, same, over, late)
            if r['attempt'] and scene in ('play', 'load', 'pause', 'retry', 'exit'):
                stats['work%d_attempt%d_stage%d_replay%d_%s' % key].add(r, same, over, late)
            if streak and (not same or not over):
                finish()
                streak = None
            if over:
                if not streak:
                    streak = [n, n, 0, scene, r['attempt']]
                streak[1:3] = [n, max(streak[2], r['active'])]
            previous = (n, key)
            category = 'play' if scene == 'play' else 'load' if scene == 'load' else 'other'
            for metric in ('active', 'interval'):
                if metric == 'interval' and not adjacent:
                    continue
                heap = hot[category, metric]
                heapq.heappush(heap, (r[metric], n, r))
                if len(heap) > top:
                    heapq.heappop(heap)
        finish()
        if not count or state.get('frames') != str(count):
            issues.add('frame count mismatch')
        summary = output('summary.csv', ['scope', 'samples', 'intervals', 'update_fps', 'render_hz', 'one_pct_low',
                                         'budgeted', 'active_over', 'active_over_ratio', 'interval_over'] +
                         [k+'_'+q+'_ms' for k in TIMES for q in ('mean','median','p95','p99','max')])
        for group, data in stats.items():
            summary.writerow([group, *data.summary(hz)])
        heavy = output('heavy.csv', ['group','rank_by','frame','scene','attempt_before','attempt','closing_stage',
                                     'stage','stage_frame','target_fps','candidate', *[k+'_ms' for k in TIMES]])
        wanted = set()
        for (category, metric), heap in sorted(hot.items()):
            for _, n, r in sorted(heap, reverse=True):
                wanted.update((n-1, n, n+1))
                costs = {k: r[k] for k in PHASES}
                costs['unassigned'] = r['active'] - sum(costs.values())
                if metric == 'interval':
                    costs['wait'] = r['wait']
                    costs['between_frames'] = r['interval'] - r['active'] - r['wait']
                heavy.writerow([category, metric, n, r['scene'], r['attempt_before'], r['attempt'], r['closing_stage'],
                                r['stage'], r['stage_frame'], r['target_fps'], max(costs, key=costs.get),
                                *[r[k]*1000/hz if r[k]>=0 else '' for k in TIMES]])
        contexts = {}
        context = output('context.csv', ['frame','scene','attempt','event','calls','inclusive_ms','max_inclusive_ms'])
        totals = defaultdict(lambda: [0,0,0])
        source = rows(root / 'events.csv', {'frame','event','calls','inclusive','max_inclusive'}, 'events', issues)
        event = next(source, None)
        for r in frames():
            while event and event['frame'] <= r['frame']:
                if event['frame'] != r['frame']:
                    issues.add('event without frame')
                else:
                    key = r['scene'], event['event']
                    t = totals[key]
                    t[0] += event['calls']
                    t[1] += event['inclusive']
                    t[2] = max(t[2], event['max_inclusive'])
                    group = ('shader' if event['event'].startswith('shader_') else
                             'storage' if event['event'].startswith(('common_', 'replay_save')) else None)
                    if group:
                        if group not in contexts:
                            contexts[group] = output(group + '-context.csv', ['frame','scene','attempt','stage',
                                'stage_frame','replay','active_ms','event','calls','inclusive_ms','max_inclusive_ms'])
                        contexts[group].writerow([r['frame'], r['scene'], r['attempt'], r['stage'], r['stage_frame'],
                            r['replay'], r['active']*1000/hz, event['event'], event['calls'],
                            event['inclusive']*1000/hz, event['max_inclusive']*1000/hz])
                    if r['frame'] in wanted:
                        context.writerow([r['frame'], r['scene'], r['attempt'], event['event'], event['calls'],
                                          event['inclusive']*1000/hz, event['max_inclusive']*1000/hz])
                event = next(source, None)
        if event:
            issues.add('event without frame')
        breakdown = output('events-summary.csv', ['scene','event','calls','inclusive_ms','max_inclusive_ms'])
        for key, (calls,total,peak) in sorted(totals.items()):
            breakdown.writerow([*key,calls,total*1000/hz,peak*1000/hz])
        detailed = settings.get('level') == 'api'
        if detailed:
            coverage, ranking = api_report(root,state,hz,frames,wanted,output,issues)
    result = '不完全 / ' + ', '.join(sorted(issues)) if issues else '完了'
    lines = ['# 実作品計測', '', result, '', '## 観測事実', '']
    for scene in ('all','play','load','pause'):
        if scene in stats:
            s = stats[scene]
            lines.append(f'- {scene} の処理予算超過は {s.budgeted} 回中 {s.active_over} 回、同一区間内の間隔超過は {s.interval_over} 回。')
    lines += ['', '## 原因候補', '', 'heavy.csv の candidate は最大の時間区分です。context.csv で前後1区間のイベントを確認してください。包含時間の加算はできません。']
    for scene in ('play', 'load'):
        if hot[scene,'active']:
            ticks, n, r = max(hot[scene,'active'])
            lines.append(f'- {scene} の最大処理時間は frame {n} の {ticks*1000/hz:.3f} ms。')
    if 'storage' in contexts:
        lines += ['', '## 共通データとリプレイ保存', '', 'storage-context.csv に読み書きの内訳を記録しました。'
                  'common_load と common_save は子の時間を含みます。']
    if 'shader' in contexts:
        lines += ['', '## シェーダー', '', 'shader-context.csv に計測区間ごとの内訳を記録しました。'
                  '同一区間の複数の処理を含むため、個別ファイルの特定や包含時間の合算はできません。']
    if detailed:
        if settings.get('api_reserve_rows') == '50000' and settings.get('api_reserve_min_ms') == '16':
            coverage.append('- 95万行以降は処理時間16ms以上の区間を優先します。100万行でAPI記録を終了します。')
        lines += ['', '## API詳細の記録範囲', '', *coverage, '', '## プレイ中のネイティブ呼び出し上位（自己時間）', '',
                  *(ranking or ['該当データなし']), '', 'ピークのVM行は展開後の行です。元ファイルと元行は未取得です。']
    lines += ['', '## 未計測', '', 'GPU実行時間、非同期ワーカー時間、OSの遅延原因。Presentには待機が含まれます。']
    (dest/'report.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('session', type=Path)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    try:
        print(analyze(args.session, args.output or args.session / 'report'))
    except (OSError, KeyError, ValueError, csv.Error) as error:
        parser.error(str(error))
