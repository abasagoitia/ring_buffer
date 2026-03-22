from invoke import task, Context


ARCHS = ["native", "x86_64"]

def build_config(ctx: Context, arch: str, debug: bool = False, test: bool = False):
    if arch not in ARCHS:
        raise ValueError(f"Invalid architecture: {arch}")

    cmd: str = f"cmake --workflow --preset {arch}"

    if debug:
        cmd += "-debug"
    else:
        cmd += "-release"

    if debug and test:
        cmd += "-test"

    if not debug and test:
        raise NotImplementedError("Can't run tests in release mode")

    ctx.run(cmd)

@task
def build_x86_64(ctx: Context, debug: bool = False, test: bool = False):
    build_config(ctx, "x86_64", debug, test)

@task
def build_native(ctx: Context, debug: bool = False, test: bool = False):
    build_config(ctx, "native", debug, test)

@task
def build_all(ctx: Context, debug: bool = False, test: bool = False):
    build_native(ctx, debug, test)
    build_x86_64(ctx, debug, test)

@task
def clean(ctx: Context):
    paths: list[str] = [
        "build",
        "output"
    ]

    for path in paths:
        ctx.run(f"rm -rf {path}")