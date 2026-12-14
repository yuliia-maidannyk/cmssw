#ifndef MLPFClusterProducer_H
#define MLPFClusterProducer_H

#include "FWCore/Framework/interface/ConsumesCollector.h"
#include "FWCore/Framework/interface/ESHandle.h"
#include "FWCore/Utilities/interface/ESGetToken.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/EventSetup.h"
#include "FWCore/Framework/interface/ESWatcher.h"
#include "FWCore/Framework/interface/Frameworkfwd.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/MessageLogger/interface/MessageLogger.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/ServiceRegistry/interface/Service.h"

#include "DataFormats/ParticleFlowReco/interface/PFCluster.h"
#include "DataFormats/ParticleFlowReco/interface/PFClusterFwd.h"
#include "DataFormats/ParticleFlowReco/interface/PFRecHit.h"
#include "DataFormats/ParticleFlowReco/interface/PFRecHitFwd.h"

#include "Geometry/CaloGeometry/interface/CaloGeometry.h"
#include "Geometry/Records/interface/CaloGeometryRecord.h"
#include "Geometry/CaloGeometry/interface/CaloSubdetectorGeometry.h"
#include "CondFormats/EcalObjects/interface/EcalChannelStatus.h"
#include "CondFormats/DataRecord/interface/EcalChannelStatusRcd.h"

#include "PhysicsTools/ONNXRuntime/interface/ONNXRuntime.h"
#include <Eigen/Dense>
#include <vector>
#include <string>

class MLPFClusterProducer : public edm::stream::EDProducer<> {

public:
  explicit MLPFClusterProducer(const edm::ParameterSet &);
  ~MLPFClusterProducer() override;

protected: 
  // void beginJob() override;
  // void endJob() override;
  void produce(edm::Event&, const edm::EventSetup&) override;

private:
  std::vector<std::string> input_names_;
  std::vector<std::vector<int64_t>> input_shapes_;
  cms::Ort::FloatArrays data_;
  std::unique_ptr<cms::Ort::ONNXRuntime> onnx_;
  
  int maskedEcalChannelStatusThreshold_;
  int cropSize_;
  int maxClusters_;
  int maxOutputClusters_;
  int overlapLimit_;
  double seedThreshold_;
  double outputThreshold_;
  bool doEnergySharing_;
  double energyScaling_;

  // Flat [iphi * 171 + (ieta + 85)] grid. It is invariant within an
  // EcalChannelStatusRcd IOV, so do not reconstruct it for every event.
  std::vector<int> deadChannelGrid_;
  edm::ESWatcher<EcalChannelStatusRcd> ecalChannelStatusWatcher_;

  edm::EDGetTokenT<reco::PFRecHitCollection> EBrechitCollection_Token_;
  edm::ESGetToken<CaloGeometry, CaloGeometryRecord> caloGeomToken_;
  edm::ESGetToken<EcalChannelStatus, EcalChannelStatusRcd> ecalStatusToken_;
  edm::EDGetTokenT<reco::PFClusterCollection> eeClusterToken_;
  edm::EDGetTokenT<reco::PFCluster::EEtoPSAssociation> eeToPSToken_;

  // helper functions
  void killDeadChannels(std::vector<float>&);
  std::vector<std::vector<float>> get_abs_pos(const int, const int, const std::vector<std::vector<Eigen::MatrixXf>>&);
  std::vector<std::vector<std::array<float, 2>>> get_rel_pos(const int, const int, const int, const std::vector<std::vector<Eigen::MatrixXf>>&);
  std::vector<std::vector<Eigen::MatrixXi>> get_channel_status_mask(const int, const std::vector<std::vector<Eigen::MatrixXf>>&);
  std::vector<std::vector<std::array<float, 2>>> get_hits(const int, const int, const int, const int,
                                                        std::vector<std::vector<Eigen::MatrixXf>>&,
                                                        std::vector<std::vector<Eigen::MatrixXi>>&,
                                                        std::vector<std::vector<Eigen::MatrixXf>>&);
  std::vector<std::array<float, 2>> get_hit_pos(const int);

};

#endif
