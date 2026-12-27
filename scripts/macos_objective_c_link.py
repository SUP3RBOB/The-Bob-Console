Import("env")

def apply_objc_to_rglfw(env, node):
    if node.name == "rglfw.c":
        return env.Object(
            node,
            CFLAGS=env["CFLAGS"] + ["-x", "objective-c"]
        )
    return node

env.AddBuildMiddleware(apply_objc_to_rglfw)