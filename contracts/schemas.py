from enum import Enum
from pydantic import Field, BaseModel, ConfigDict

class PipeMaterial(Enum):
    
    NON_LEAD=1
    LEAD=2
    GRR=3               #Galvanized requiring replacement
    UNKNOWN=4 

class VerificationSource(Enum):

    UNVERIFIED=1        #Material is unknown or unconfirmed
    RECORD_BASED=2      #From utility records/CSVs
    VERIFIED_BY_DIG=3   #Physically verified by field_dig_event

class service_line_record(BaseModel):
    model_config = ConfigDict(extra="forbid")

    record_id: int = Field(default=0, ge=0)
    pwsid: str = ""
    street_addr: str = ""
    zip_code: int = Field(default=0, ge=0)
    lat: float = Field(default=0.0, ge=-90.0, le=90)
    lon: float = Field(default=0.0, ge=-180.0, le=180.0)
    year_built: int = Field(default=0, ge=0)
    util_mat: PipeMaterial = PipeMaterial.UNKNOWN
    cust_mat: PipeMaterial = PipeMaterial.UNKNOWN
    all_mat: PipeMaterial = PipeMaterial.UNKNOWN
    verif_source: VerificationSource = VerificationSource.UNVERIFIED

class parcel_record(BaseModel):
    model_config = ConfigDict(extra="forbid")

    record_id: int = Field(default=0, ge=0)
    street_addr: str = ""
    zip_code: int = Field(default=0, ge=0)
    lat: float = Field(default=0.0, ge=-90.0, le=90)
    lon: float = Field(default=0.0, ge=-180.0, le=180.0)
    year_built: int = Field(default=0, ge=0)

class spatial_features(BaseModel):
    model_config = ConfigDict(extra="forbid")

    record_id: int = Field(default=0, ge=0)
    matched_year_built: int = Field(default=0, ge=0)
    address_match_score: float = Field(default=0.0, ge=0.0, le=1.0)

    known_neighbors_50: int = Field(default=0, ge=0)
    known_neighbors_100: int = Field(default=0, ge=0)
    known_neighbors_250: int = Field(default=0, ge=0)

    lead_ratio_50: float = -1.0
    lead_ratio_100: float = -1.0
    lead_ratio_250: float = -1.0
    nearest_lead_dist: float = -1.0
    confirmed_lead_250: int = Field(default=0, ge=0)

class field_dig_event(BaseModel):
    model_config = ConfigDict(extra="forbid")

    dig_date: int = Field(default=0, ge=0)#Representing date as MMDDYYYY
    record_id: int = Field(default=0, ge=0)
    street_addr: str = ""
    lat: float = Field(default=0.0, ge=-90.0, le=90.0)
    lon: float = Field(default=0.0, ge=-180.0, le=180.0)
    util_mat: PipeMaterial = PipeMaterial.UNKNOWN
    cust_mat: PipeMaterial = PipeMaterial.UNKNOWN

class prediction_record(BaseModel):
    model_config = ConfigDict(extra="forbid")

    record_id: int = Field(default=0, ge=0)
    street_addr: str = ""
    lat: float = Field(default=0.0, ge=-90.0, le=90.0)
    lon: float = Field(default=0.0, ge=-180, le=180)
    lead_prob: float = Field(default=0.0, ge=0.0, le=1.0)
    dig_score: float = 0