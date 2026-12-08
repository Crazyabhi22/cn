#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/applications-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
NodeContainer nodes;
nodes.Create(2);

PointToPointHelper p2p;
p2p.SetDeviceAttribute("DataRate",StringValue("5Mbps"));
p2p.SetChannelAttribute("Delay",StringValue("2ms"));

NetDeviceContainer device;
device=p2p.Install(nodes);

InternetStackHelper stack;
stack.Install(nodes);

Ipv4AddressHelper address;
address.SetBase("10.1.1.0","255.255.255.0");

Ipv4InterfaceContainer interface;
interface=address.Assign(device);

UdpServerHelper server(9);
ApplicationContainer serverapp=server.Install(nodes.Get(1));
serverapp.Start(Seconds(1.0));
serverapp.Stop(Seconds(10.0));

UdpClientHelper client(interface.GetAddress(1),9);
client.SetAttribute("MaxPackets",UintegerValue(1));
client.SetAttribute("Interval",TimeValue(Seconds(1.0)));
client.SetAttribute("PacketSize",UintegerValue(1024));
ApplicationContainer clientapp=client.Install(nodes.Get(0));
clientapp.Start(Seconds(2.0));
clientapp.Stop(Seconds(10.0));

AnimationInterface anim("1.xml");
anim.SetConstantPosition(nodes.Get(1),10.0,10.0);
anim.SetConstantPosition(nodes.Get(0),20.0,30.0);

Simulator::Run();
Simulator::Destroy();

return 0;
}
