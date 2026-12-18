"""
Author: Nathan Stevens
"""

from enum import Enum

class PipeMaterial(Enum):
    NON_LEAD = 1
    LEAD = 2
    GRR = 3     # galvanized requiring replacement
    UNKNOWN = 4


_ALIASES: dict[str, PipeMaterial] = {
    # Lead
    "lead": PipeMaterial.LEAD,
    "pb": PipeMaterial.LEAD,
    # Galvanized 
    "galvanized": PipeMaterial.GRR,
    "galv": PipeMaterial.GRR,
    "grr": PipeMaterial.GRR,
    # Non-lead
    "copper": PipeMaterial.NON_LEAD,
    "cu": PipeMaterial.NON_LEAD,
    "plastic": PipeMaterial.NON_LEAD,
    "pvc": PipeMaterial.NON_LEAD,
    "pe": PipeMaterial.NON_LEAD,
    "hdpe": PipeMaterial.NON_LEAD,
    "pex": PipeMaterial.NON_LEAD,
    "ductile iron": PipeMaterial.NON_LEAD,
    "cast iron": PipeMaterial.NON_LEAD,
    "non-lead": PipeMaterial.NON_LEAD,
    "non lead": PipeMaterial.NON_LEAD,
    "nonlead": PipeMaterial.NON_LEAD,
    "confirmed lead service line": PipeMaterial.LEAD,
    "no lead service line": PipeMaterial.NON_LEAD,

}


def normalize_material(raw: str | None) -> PipeMaterial:
    if not isinstance(raw, str):
        return PipeMaterial.UNKNOWN
    key = " ".join(raw.split()).lower()
    key = key.split(";")[0].split(".")[0].strip()
    return _ALIASES.get(key, PipeMaterial.UNKNOWN)

