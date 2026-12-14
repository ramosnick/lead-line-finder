"""
Author: Nathan Stevens
"""


from ai_agent.material_normalizer import PipeMaterial


_SEVERITY: dict[PipeMaterial, int] = {
    # How bad each material is
    PipeMaterial.NON_LEAD: 0,
    PipeMaterial.UNKNOWN: 1,
    PipeMaterial.GRR: 2,
    PipeMaterial.LEAD: 3,
}


def combine_materials(util_mat: PipeMaterial, cust_mat: PipeMaterial) -> PipeMaterial:
    """Combine the utility and customer sides into one classification for 
    the whole line

    Worst side wins: LEAD > GRR > UNKNOWN > NON_LEAD
    Source: EPA template "Classifying SLs" Table 1, and CDPHE form column J.
    """
    return max(util_mat, cust_mat, key=_SEVERITY.get)