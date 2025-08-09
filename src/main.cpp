/*************************************************************************\
* Copyright (c) 2025, Michael Davidsaver
* SPDX-License-Identifier: BSD-3
* See COPYRIGHT and LICENSE files
\*************************************************************************/

#include <iostream>
#include <memory>

#include <signal.h>

#include <rpc/rpc.h>
#include "vxi11core.h"
#include "vxi11.h"

namespace {
using namespace vxi11;

template<typename T>
struct Cleaner;
template<>
struct Cleaner<SVCXPRT> {
    void operator()(SVCXPRT* svr) const {
        svc_destroy(svr);
    }
};

template<typename T>
using clean_ptr = std::unique_ptr<T, Cleaner<T>>;

} // namespace

extern "C" {
void
device_async_1(struct svc_req *rqstp, SVCXPRT *transp);
void
device_core_1(struct svc_req *rqstp, SVCXPRT *transp);
}

Context* vxi11::gblctxt;

int main(int argc, char *argv[])
{
    pmap_unset (DEVICE_ASYNC, DEVICE_ASYNC_VERSION);
    pmap_unset (DEVICE_CORE, DEVICE_CORE_VERSION);

    clean_ptr<SVCXPRT> udp(svcudp_create(RPC_ANYSOCK)),
                      tcp(svctcp_create(RPC_ANYSOCK, 0, 0));
    if(!udp || !tcp){
        fprintf (stderr, "cannot create services.");
        return 1;
    }
    std::cout<<"Ports  udp:"<<udp->xp_port<<" tcp:"<<tcp->xp_port<<std::endl;

    // TODO: svc_register() indirectly leaks via pmap_set()

    if (!svc_register(udp.get(), DEVICE_ASYNC, DEVICE_ASYNC_VERSION, device_async_1, IPPROTO_UDP)) {
        fprintf (stderr, "%s", "unable to register (DEVICE_ASYNC, DEVICE_ASYNC_VERSION, udp).");
        exit(1);
    }
    if (!svc_register(udp.get(), DEVICE_CORE, DEVICE_CORE_VERSION, device_core_1, IPPROTO_UDP)) {
        fprintf (stderr, "%s", "unable to register (DEVICE_CORE, DEVICE_CORE_VERSION, udp).");
        exit(1);
    }
    if (!svc_register(tcp.get(), DEVICE_ASYNC, DEVICE_ASYNC_VERSION, device_async_1, IPPROTO_TCP)) {
        fprintf (stderr, "%s", "unable to register (DEVICE_ASYNC, DEVICE_ASYNC_VERSION, tcp).");
        exit(1);
    }
    if (!svc_register(tcp.get(), DEVICE_CORE, DEVICE_CORE_VERSION, device_core_1, IPPROTO_TCP)) {
        fprintf (stderr, "%s", "unable to register (DEVICE_CORE, DEVICE_CORE_VERSION, tcp).");
        exit(1);
    }

    Context ctxt;

    gblctxt = &ctxt; // TODO: how to pass context?  (can't use xp_p*)

    struct sigaction act{};
    act.sa_flags = SA_RESTART;
    act.sa_sigaction = [](int, siginfo_t *, void *) {
        svc_exit();
    };

    sigaction(SIGINT, &act, nullptr);
    sigaction(SIGTERM, &act, nullptr);

    std::cerr<<"Running"<<std::endl;
    svc_run ();
    std::cerr<<"Stopping"<<std::endl;
    gblctxt = nullptr;

    pmap_unset (DEVICE_ASYNC, DEVICE_ASYNC_VERSION);
    pmap_unset (DEVICE_CORE, DEVICE_CORE_VERSION);

    return 0;
}
