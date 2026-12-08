
#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/packet-sink.h"

using namespace ns3;

int main ()
{
    NodeContainer nodes;
    nodes.Create (2);

    PointToPointHelper p;
    p.SetDeviceAttribute ("DataRate", StringValue ("500Kbps"));
    p.SetChannelAttribute ("Delay", StringValue ("5ms"));

    NetDeviceContainer devices = p.Install (nodes);

    InternetStackHelper internet;
    internet.Install (nodes);

    Ipv4AddressHelper address;
    address.SetBase ("10.1.1.0", "255.255.255.0");
    Ipv4InterfaceContainer interfaces = address.Assign (devices);

    BulkSendHelper source ("ns3::TcpSocketFactory",
        InetSocketAddress (interfaces.GetAddress (1), 9));

    source.SetAttribute ("MaxBytes", UintegerValue (0));

    ApplicationContainer sourceApps = source.Install (nodes.Get (0));
    sourceApps.Start (Seconds (0.0));
    sourceApps.Stop (Seconds (10.0));

    PacketSinkHelper sink ("ns3::TcpSocketFactory",
        InetSocketAddress (Ipv4Address::GetAny (), 9));

    ApplicationContainer sinkApps = sink.Install (nodes.Get (1));
    sinkApps.Start (Seconds (0.0));
    sinkApps.Stop (Seconds (10.0));

    AsciiTraceHelper ascii;
    p.EnableAsciiAll (ascii.CreateFileStream ("tcp-bulk.tr"));

    Simulator::Stop (Seconds (10.0));
    Simulator::Run ();

    Ptr<PacketSink> sink1 =
        DynamicCast<PacketSink> (sinkApps.Get (0));

    std::cout << "Total Bytes Received: "
              << sink1->GetTotalRx () << std::endl;

    Simulator::Destroy ();

    return 0;
}
