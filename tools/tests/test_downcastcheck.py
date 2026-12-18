"""Small translation units for downcastcheck, independent of the installed game."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import downcastcheck as check

SOURCE = """
struct CTask { virtual int GetTaskType() = 0; };
struct Gun : CTask { void* info; char command; int GetTaskType(); };
struct Control : CTask { int timer; char changed; int GetTaskType(); };
int Gun::GetTaskType() { return 0x3f9; }
int Control::GetTaskType() { return 1020; }
struct CTaskManager {
    CTask* GetTaskSecondary(int);
    void SetTaskSecondary(CTask*, int);
};
struct CPedIntelligence {
    CTaskManager m_TaskMgr;
    CTask* GetTaskUseGun();
};
CTask* CPedIntelligence::GetTaskUseGun() {
    CTaskManager* tm = (&m_TaskMgr);
    if (tm->GetTaskSecondary(0) && tm->GetTaskSecondary(0)->GetTaskType() == 0x3f9)
        return tm->GetTaskSecondary(0);
    return 0;
}
struct Event { virtual int GetEventType() = 0; };
struct Hit : Event { int GetEventType(); };
struct Fire : Event { int GetEventType(); };
int Hit::GetEventType() { return 1017; }
int Fire::GetEventType() { return 4; }
void f(CPedIntelligence* p, CPedIntelligence* q, CTask* t, Gun* gun, Event* e) {
%s
}
"""


class DowncastTests(unittest.TestCase):
    def run_case(self, body, extra='', *, audit=False):
        text = SOURCE % body + extra
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / 'test.cpp'
            src.write_text(text)
            entry = dict(file=str(src), arguments=['clang++', '--target=i686-pc-windows-msvc', str(src)])
            rows, error = check.scan((entry, *check.index([text]), audit))
            self.assertIsNone(error)
            return rows

    def test_slot_layout(self):
        rows = self.run_case("""
            if (p->GetTaskUseGun()) {
                CTask* x = (&p->m_TaskMgr)->GetTaskSecondary(0);
                ((Control*)x)->changed = 2;
            }""")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0][2:7], ('wrong-task-cast', 'GetTaskType == 1017', 'Gun', 'Control', 'changed'))
        self.assertIn('x86 +0x8, x64 command +0x10, changed +0xc overlaps info', rows[0][-1])

    def test_distinct_slot_owner_and_good_cast(self):
        self.assertFalse(self.run_case("""
            if (p->GetTaskUseGun()) {
                ((Control*)p->m_TaskMgr.GetTaskSecondary(1))->changed = 2;
                ((Control*)q->m_TaskMgr.GetTaskSecondary(0))->changed = 2;
                ((Gun*)p->m_TaskMgr.GetTaskSecondary(0))->command = 2;
            }
            ((Control*)p->m_TaskMgr.GetTaskSecondary(0))->changed = 2;"""))

    def test_invalidation(self):
        self.assertFalse(self.run_case("""
            if (p->GetTaskUseGun()) {
                p->m_TaskMgr.SetTaskSecondary(t, 0);
                ((Control*)p->m_TaskMgr.GetTaskSecondary(0))->changed = 2;
            }
            if (t->GetTaskType() == 1017) {
                if (q) t = q->m_TaskMgr.GetTaskSecondary(1);
                ((Control*)t)->changed = 1;
            }"""))

    def test_proof_kinds(self):
        body = """
            ((Control*)gun)->changed = 1;
            ((Control*)p->GetTaskUseGun())->changed = 2;
            if (e && e->GetEventType() == 1017) (void)(Fire*)e;
            if (t->GetTaskType() != 1017) return;
            ((Control*)t)->changed = 1;"""
        rows = self.run_case(body)
        self.assertEqual([r[2] for r in rows], ['wrong-task-cast', 'wrong-event-cast', 'wrong-task-cast'])
        audit = self.run_case(body, audit=True)
        self.assertEqual(audit[0][2], 'sibling-cast')
        self.assertEqual(audit[1:], rows)

    def test_nonunique_and_disjunction(self):
        self.assertFalse(self.run_case("""
            if (t->GetTaskType() == 1017) (void)(Control*)t;
            if (e->GetEventType() == 1017 || q) (void)(Fire*)e;
            (void)(CTask*)gun;
        """, "struct Other : CTask { int GetTaskType(); }; int Other::GetTaskType() { return 1017; }", audit=True))


if __name__ == '__main__':
    unittest.main()
