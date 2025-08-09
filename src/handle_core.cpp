/*************************************************************************\
* Copyright (c) 2025, Michael Davidsaver
* SPDX-License-Identifier: BSD-3
* See COPYRIGHT and LICENSE files
\*************************************************************************/

#include <iostream>
#include <stdexcept>
#include <algorithm>

#include "vxi11core.h"
#include "vxi11.h"

using namespace vxi11;

#define TRY \
    auto& ctxt = *gblctxt; \
    (void)ctxt; \
    *result = {}; /* not initialized by caller! */ \
    try

#define CATCH() \
    catch(std::exception& e) { \
        result->error = (Device_ErrorCode)Status::IO; \
        std::cerr<<"Unhandled exception in "<<__func__<<" : "<<e.what()<<std::endl; \
    }

constexpr size_t maxRecv = 4096;

bool_t
device_abort_1_svc(Device_Link arg1, Device_Error *result,  struct svc_req *rqstp)
{
    std::cout<<__func__<<" "<<arg1<<std::endl;
    result->error = (Device_ErrorCode)Status::Ok;
    return 1;
}

int
device_async_1_freeresult (SVCXPRT *transp, xdrproc_t xdr_result, caddr_t result)
{
	xdr_free (xdr_result, result);

    // TODO: anything?

	return 1;
}

bool_t
create_link_1_svc(Create_LinkParms arg1, Create_LinkResp *result,  struct svc_req *rqstp)
{
    std::cout<<__func__<<" "<<arg1.clientId<<","<<arg1.device<<std::endl;
    TRY {
        result->lid = 42;
        result->abortPort = rqstp->rq_xprt->xp_port; // TODO abort on different port?
        result->maxRecvSize = maxRecv;
        result->error = (Device_ErrorCode)Status::Ok;
    }CATCH()
    return 1;
}

bool_t
device_write_1_svc(Device_WriteParms arg1, Device_WriteResp *result,  struct svc_req *rqstp)
{
    TRY {
        auto pos = ctxt.cmd.size();
        ctxt.cmd.resize(pos + arg1.data.data_len);

        std::copy(arg1.data.data_val,
                  arg1.data.data_val + arg1.data.data_len,
                    ctxt.cmd.begin() + pos);

        if(arg1.flags & (int)Flags::End) {
            auto cbuf(std::move(ctxt.cmd)); // consume

            cbuf.push_back('\0');
            const auto cmd = (char*)cbuf.data();
            std::cout<<"Write: "<<(char*)cmd<<std::endl;

            std::string repl;

            if(strcmp(cmd, "*IDN?")==0) {
                repl = "vxi11sim,0.0";
            } else {
                repl = "Invalid command";
            }

            if(!repl.empty()) {
                auto& rbuf = ctxt.resp.emplace_back(repl.size());
                std::copy(repl.begin(),
                          repl.end(),
                          rbuf.begin());
            }
        }

        result->size = arg1.data.data_len;
        result->error = (Device_ErrorCode)Status::Ok;
    }CATCH()
    return 1;
}

bool_t
device_read_1_svc(Device_ReadParms arg1, Device_ReadResp *result,  struct svc_req *rqstp)
{
    TRY {
        auto nReq = std::min(maxRecv, size_t(arg1.requestSize));

        if(!ctxt.resp.empty()) {
            auto& buf = ctxt.resp.front();
            auto nread = std::min(nReq, buf.size());
            // TODO: handle term char

            result->data.data_val = (char*)mem_alloc(nread);
            if(!result->data.data_val)
                throw std::bad_alloc();

            memcpy(result->data.data_val,
                   buf.data(),
                   nread);
            result->data.data_len = nread;

            if(nread < buf.size()) {
                std::copy(buf.begin()+nread,
                          buf.end(),
                          buf.begin());
                buf.resize(buf.size()-nread);

            } else {
                ctxt.resp.pop_front();
                result->reason |= (int)Reason::END;
            }

            if(result->data.data_len >= arg1.requestSize)
                result->reason |= (int)Reason::REQCNT;
        }

        if(result->data.data_len==0)
            result->error = (Device_ErrorCode)Status::IO;
        else
            result->error = (Device_ErrorCode)Status::Ok;
    }CATCH()
    return 1;
}

bool_t
device_readstb_1_svc(Device_GenericParms arg1, Device_ReadStbResp *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_trigger_1_svc(Device_GenericParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_clear_1_svc(Device_GenericParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_remote_1_svc(Device_GenericParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_local_1_svc(Device_GenericParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_lock_1_svc(Device_LockParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_unlock_1_svc(Device_Link arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_enable_srq_1_svc(Device_EnableSrqParms arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
device_docmd_1_svc(Device_DocmdParms arg1, Device_DocmdResp *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
destroy_link_1_svc(Device_Link arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    if(arg1==42)
        result->error = (Device_ErrorCode)Status::Ok;
    else
        result->error = (Device_ErrorCode)Status::InvalidLinkID;
    return 1;
}

bool_t
create_intr_chan_1_svc(Device_RemoteFunc arg1, Device_Error *result,  struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

bool_t
destroy_intr_chan_1_svc(Device_Error *result, struct svc_req *rqstp)
{
    *result = {};
    result->error = (Device_ErrorCode)Status::OpNotSupport;
    return 1;
}

int
device_core_1_freeresult (SVCXPRT *transp, xdrproc_t xdr_result, caddr_t result)
{
	xdr_free (xdr_result, result);

    // TODO: anything?

	return 1;
}
