import os
import tempfile

from ._core import Circuit


def _repr_svg_(self):
    try:
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "circuit.svg")
            self.visualise(path)
            with open(path) as f:
                return f.read()
    except Exception:
        return None


Circuit._repr_svg_ = _repr_svg_

__all__ = ["Circuit"]