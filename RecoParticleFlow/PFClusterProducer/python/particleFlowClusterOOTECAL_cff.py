import FWCore.ParameterSet.Config as cms
from RecoParticleFlow.PFClusterProducer.particleFlowClusterECAL_cff import *
from RecoParticleFlow.PFClusterProducer.particleFlowClusterECAL_cff import _particleFlowClusterECALStandard

particleFlowClusterOOTECAL = _particleFlowClusterECALStandard.clone(
    inputECAL = "particleFlowClusterOOTECALUncorrected"
)

