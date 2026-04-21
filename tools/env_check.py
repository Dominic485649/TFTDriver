"""检查构建和工具链环境。"""

from __future__ import annotations

import importlib.util
import shutil
import sys


def check_command(command: str) -> bool:
    """检查命令是否在 PATH 中。"""
    return shutil.which(command) is not None


def check_module(module_name: str) -> bool:
    """检查 Python 模块是否可导入。"""
    return importlib.util.find_spec(module_name) is not None


def main() -> int:
    """输出环境检查结果。"""
    print(f"Python: {sys.version.split()[0]}")
    print(f"CMake: {'OK' if check_command('cmake') else 'MISSING'}")
    print(f"SDCC: {'OK' if check_command('sdcc') else 'MISSING'}")
    print(f"packihx: {'OK' if check_command('packihx') else 'MISSING'}")
    print(f"Pillow: {'OK' if check_module('PIL') else 'MISSING'}")
    print(f"Jinja2: {'OK' if check_module('jinja2') else 'MISSING'}")
    print(f"stcgal: {'OK' if (check_command('stcgal') or check_module('stcgal')) else 'MISSING'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
