#pragma once
#include <grpcpp/grpcpp.h>
#include "message.grpc.pb.h"
#include "const.h"
#include "Singleton.h"
using grpc::Channel;
using grpc::Status;
using grpc::ClientContext;
using message::GetVarifyReq;
using message::GetVarifyResp;
using message::VarifyService;
class VerifyGrpcClient:public Singleton<VerifyGrpcClient>{
    friend class Singleton<VerifyGrpcClient>;
public:
    GetVarifyResp GetVarifyCode(std::string email){
        ClientContext context;
        GetVarifyResp reply;
        GetVarifyReq request;
        request.set_email(email);
        Status status = stub_->GetVarifyCode(&context,request,&reply);
        if(status.ok()){
            return reply;
        }else{
            reply.set_error(ErrorCodes::RPCFailed);
            return reply;
        }
    }
private:
    VerifyGrpcClient(){
        std::shared_ptr<Channel> channel = grpc::CreateChannel("localhost:50051",grpc::InsecureChannelCredentials());
        stub_ = VarifyService::NewStub(channel);
    }
    std::unique_ptr<VarifyService::Stub> stub_;
};