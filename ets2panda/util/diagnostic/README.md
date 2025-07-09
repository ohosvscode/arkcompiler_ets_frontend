# Diagnostic YAMLs
These files encode the various diagnostic messages that es2panda might emit.

## Quickstart
### Install deps
You might need to run `scripts/install-deps-ubuntu -i=test` if you haven't done so in a while.

Or you can run `pip install numpy ruamel.yaml`.

### Normalizing
After any YAML modification, run either of these:
```bash
# to normalize all diagnostic YAMLs:
ets_frontend/ets2panda/scripts/normalize_yaml --all
```

```bash
# to only normalize somefile.yaml
ets_frontend/ets2panda/scripts/normalize_yaml somefile.yaml
```

### Adding new diagnostics
Add them before the graveyard, do not add an `id` field, then run `normalize_yaml`, as described above.

```yaml
...
- name: YIELD_IN_GENERATOR_PARAM
  id: 54
  message: "Yield is not allowed in generator parameters."

- name: MY_NEW_DIAGNOSTIC
  message: Oops, something happened
  # *NO* `id` field!

graveyard:
- 317
# See ets_frontend/ets2panda/util/diagnostic/README.md before contributing.
```

### Deleting already committed diagnostics
Copy the `id` to the graveyard, then delete the diagnostic entry, then run `normalize_yaml` as described above.

See `semantic.yaml` for an example of how it should look.

```yaml
- name: YIELD_IN_GENERATOR_PARAM
  id: 54
  message: "Yield is not allowed in generator parameters."

# Removed diagnostic:
# - name: MY_NEW_DIAGNOSTIC
#   id: 12345
#   message: Oops, something happened

graveyard:
- ...
- 12345 # copied from the removed diagnostic
# See ets_frontend/ets2panda/util/diagnostic/README.md before contributing.
```

### Checking
YAMLs are checked at build time in `ets_frontend/ets2panda/util/diagnostic/diagnostic.rb`.

## Background
Adding new diagnostics at the end of diagnostic YAMLs used to result in lots of Git conflicts, because everyone was trying to modify the same part of the same file.

This first problem was mostly solved by sorting diagnostics by their name.

That still left the problem of unique but human-friendly identifiers, which was (mostly) solved by generating IDs randomly.  `normalize_yaml` has an explanation of the math behind this.

The deleted ids were also not tracked, so the graveyard was added.  It is also kept sorted to minimize conflicts and to make it easier to find ids.
