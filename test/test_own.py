import os

from base_test import BaseShellTest


class TestShellOwn(BaseShellTest):
    def test_eof_without_newline(self):
        self.execute("echo hello", "hello")

    def test_only_spaces(self):
        self.execute("   \t   \necho ok", "ok")

    def test_absolute_path(self):
        self.execute("/bin/echo hello", "hello")

    def test_no_args(self):
        self.execute("/bin/true", "")

    def test_many_args(self):
        self.execute("echo a b c d e f g h i j k l", "a b c d e f g h i j k l")

    def test_tabs_and_spaces(self):
        self.execute("\techo\t\thello  \t world\t", "hello world")

    def test_env_passed(self):
        os.environ["VTSH_TEST_VAR"] = "hello_env"
        self.execute("printenv VTSH_TEST_VAR", "hello_env")
        del os.environ["VTSH_TEST_VAR"]

    def test_command_not_found(self):
        self.execute("no_such_command_xyz", "Command not found")

    def test_not_executable(self):
        self.add_test_file("./not_exec")

        with open("./not_exec", "w") as f:
            f.write("echo hi\n")
        os.chmod("./not_exec", 0o644)
        self.execute("./not_exec\necho alive", "alive")

    def test_shell_survives_errors(self):
        self.execute("no_such_command_xyz\necho alive", "Command not found\nalive")

    def test_shell_survives_bad_syntax(self):
        status, stdout = self.shell.execute("ls |\n| | |\necho alive")

        self.assertEqual(status, 0)
        self.assertTrue(stdout.endswith("alive"))

    def test_exit(self):
        self.execute("echo before\nexit\necho after", "before")

    def test_cd(self):
        self.execute("cd /tmp\npwd", "/tmp")

    def test_cd_relative(self):
        self.execute("cd /usr\ncd bin\npwd", "/usr/bin")

    def test_pipe_two(self):
        self.execute("echo hello | wc -c", "6")

    def test_pipe_many(self):
        self.execute("echo hello | cat | cat | cat | wc -c", "6")

    def test_pipe_eof(self):
        self.execute("printf a\\nb\\nc\\n | wc -l", "3")

    def test_pipe_sigpipe(self):
        self.execute("yes | head -n 1", "y")

    def test_pipe_then_command(self):
        self.execute("echo a | cat\necho b", "a\nb")
