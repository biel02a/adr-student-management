import pathlib
import subprocess
import tempfile
import unittest
ROOT = pathlib.Path(__file__).resolve().parents[1]
class ADRTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.tmp.cleanup)
        cls.exe = pathlib.Path(cls.tmp.name) / "adr"
        subprocess.run(["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror",
                        str(ROOT/"src/main.c"), "-o", str(cls.exe)], check=True)
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        self.db = pathlib.Path(self.dir.name) / "alunos.tsv"
    def run_cmd(self, *args):
        return subprocess.run([str(self.exe), str(self.db), *args], capture_output=True, text=True)
    def test_ciclo(self):
        self.assertEqual(self.run_cmd("admin","cadastrar","1","Aluno Exemplo").returncode,0)
        self.assertEqual(self.run_cmd("admin","nota","1","8.5").returncode,0)
        self.assertIn("8.50",self.run_cmd("aluno","buscar","1").stdout)
        self.assertEqual(self.run_cmd("admin","remover","1").returncode,0)
        self.assertNotEqual(self.run_cmd("aluno","buscar","1").returncode,0)
    def test_validacao(self):
        self.assertEqual(self.run_cmd("admin","cadastrar","1","Exemplo").returncode,0)
        for args in [("admin","cadastrar","1","Outro"),("admin","nota","1","11"),
                     ("admin","nota","1","nan"),("aluno","remover","1")]:
            self.assertNotEqual(self.run_cmd(*args).returncode,0)
        self.assertIn("0.00",self.run_cmd("admin","buscar","1").stdout)
    def test_dados_corrompidos(self):
        self.db.write_text("registro invalido\n")
        self.assertNotEqual(self.run_cmd("admin","cadastrar","1","Exemplo").returncode,0)
        self.assertEqual(self.db.read_text(),"registro invalido\n")
if __name__=="__main__":
    unittest.main()
