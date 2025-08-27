#include "source/extensions/health_check/event_sinks/grpc/grpc_sink_impl.h"
#include "envoy/extensions/health_check/event_sinks/grpc/v3/grpc.pb.h"
#include "envoy/extensions/health_check/event_sinks/grpc/v3/grpc.pb.validate.h"
#include "envoy/registry/registry.h"

#include "source/common/grpc/async_client_impl.h"
#include "source/common/protobuf/utility.h"
#include "source/common/common/assert.h"
#include "source/common/common/utility.h"
#include "source/common/config/utility.h"

namespace Envoy {
namespace Extensions {

HealthCheckEventGrpcSink::HealthCheckEventGrpcSink(
    Grpc::RawAsyncClientSharedPtr client)
    : GrpcMetricsStreamer<envoy::service::event_reporting::v3::StreamEventsRequest,
                          envoy::service::event_reporting::v3::StreamEventsResponse>(raw_async_client),
        service_method_(*Protobuf::DescriptorPool::generated_pool()->FindMethodByName(
          "envoy.service.event_reporting.v3.EventReportingService.StreamEvents")) {}

void HealthCheckEventGrpcSink::log(envoy::data::core::v3::HealthCheckEvent event) {
  envoy::service::event_reporting::v3::StreamEventsRequest message;
  google::protobuf::Any event_any;
  event_any.PackFrom(health_event);
  message.add_events()->CopyFrom(event_any);

  if (stream_ == nullptr) {
    ENVOY_LOG(debug, "Establishing new gRPC metrics service stream");
    stream_ = client_->start(service_method_, *this, Http::AsyncClient::StreamOptions());
    // Add identifier
  }

  if (stream_ == nullptr) {
    ENVOY_LOG(error,
              "unable to establish events service stream. Will retry on the next event");
    return;
  }

  stream_->sendMessage(message, false);
}

HealthCheckEventSinkPtr HealthCheckEventGrpcSinkFactory::createHealthCheckEventSink(
    const ProtobufWkt::Any& config, Server::Configuration::HealthCheckerFactoryContext& context) {
  const auto& validator_config = Envoy::MessageUtil::anyConvertAndValidate<
      envoy::extensions::health_check::event_sinks::grpc::v3::GrpcHealthCheckEventSinkConfig>(
      config, context.messageValidationVisitor());
  const auto& grpc_service = validator_config.grpc_service();

  auto client_or_error = context.clusterManager().grpcAsyncClientManager().getOrCreateRawAsyncClient(
      grpc_service, context.scope(), false);
  THROW_IF_STATUS_NOT_OK(client_or_error, throw);

  return std::make_unique<HealthCheckEventGrpcSink>(client_or_error.value());
}

REGISTER_FACTORY(HealthCheckEventGrpcSinkFactory, HealthCheckEventSinkFactory);

} // namespace Extensions
} // namespace Envoy