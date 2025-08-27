#pragma once

#include "source/extensions/health_check/event_sinks/grpc/grpc_sink_impl.h"

#include "envoy/extensions/health_check/event_sinks/grpc/v3/grpc.pb.h"
#include "envoy/extensions/health_check/event_sinks/grpc/v3/grpc.pb.validate.h"
#include "envoy/upstream/health_check_event_sink.h"

namespace Envoy {
namespace Upstream {

class HealthCheckEventGrpcSink : public HealthCheckEventSink {
public:
    explicit HealthCheckEventGrpcSink(
            const envoy::extensions::health_check::event_sinks::grpc::v3::GrpcHealthCheckEventSinkConfig& config);

    void log(envoy::data::core::v3::HealthCheckEvent event) override;

private:
    // Add gRPC client or stub members here as needed.
};

class HealthCheckEventGrpcSinkFactory : public HealthCheckEventSinkFactory {
public:
    HealthCheckEventGrpcSinkFactory() = default;

    HealthCheckEventSinkPtr
    createHealthCheckEventSink(const ProtobufWkt::Any& config,
                                                         Server::Configuration::HealthCheckerFactoryContext& context) override;

    std::string name() const override { return "envoy.health_check.event_sink.grpc"; }

    ProtobufTypes::MessagePtr createEmptyConfigProto() override {
        return ProtobufTypes::MessagePtr{
                new envoy::extensions::health_check::event_sinks::grpc::v3::GrpcHealthCheckEventSinkConfig()};
    }
};
} // namespace Upstream
} // namespace Envoy
