import time
from pathlib import Path
from typing import Annotated

import typer
from rich import print

from scripts.commands.build import run as run_build


def snapshot(pattern: str) -> dict[Path, int]:
    return {p: p.stat().st_mtime_ns for p in Path().glob(pattern) if p.is_file()}


def run(
    pattern: Annotated[str, typer.Argument(help="Glob, e.g. 'lib/game/**/*.cpp'")],
    interval: Annotated[float, typer.Option("--interval", "-i")] = 1.0,
):
    last = snapshot(pattern)
    print(f"[dim]watching {len(last)} files matching {pattern}[/dim]")
    while True:
        time.sleep(interval)
        current = snapshot(pattern)
        if current == last:
            continue
        last = current
        try:
            print("[yellow]detected changes! building..[/yellow]")
            run_build()
            print("[green]build ok[/green]")
        except typer.Exit:
            pass
