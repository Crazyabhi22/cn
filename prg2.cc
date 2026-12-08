#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/csma-module.h"
#include "ns3/applications-module.h"
#include "ns3/ipv4-global-routing-helper.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
uint32_t ncsma=3;
NodeContainer p2pn;
p2pn.Create(2);

NodeContainer csman;
csman.Add(p2pn.Get(1));
csman.Create(ncsma);

PointToPointHelper p2p;
p2p.SetDeviceAttribute("DataRate",StringValue("1Mbps"));
p2p.SetChannelAttribute("Delay",StringValue("2ms"));

NetDeviceContainer n=p2p.Install(p2pn);

CsmaHelper csma;
csma.SetChannelAttribute("DataRate",StringValue("100Mbps"));
csma.SetChannelAttribute("Delay",TimeValue(NanoSeconds(6560)));

NetDeviceContainer cn=csma.Install(csman);

InternetStackHelper stack;
stack.Install(p2pn.Get(0));
stack.Install(csman);

Ipv4AddressHelper address;
address.SetBase("10.1.1.0","255.255.255.0");
address.Assign(n);
address.SetBase("10.1.2.0","255.255.255.0");
Ipv4InterfaceContainer interface=address.Assign(cn);

Ipv4GlobalRoutingHelper::PopulateRoutingTables();

UdpServerHelper server(9);
ApplicationContainer serverapp=server.Install(csman.Get(2));
serverapp.Start(Seconds(1.0));
serverapp.Stop(Seconds(10.0));

UdpClientHelper client(interface.GetAddress(2),9);
client.SetAttribute("MaxPackets",UintegerValue(1));
client.SetAttribute("Interval",TimeValue(Seconds(1.0)));
client.SetAttribute("PacketSize",UintegerValue(1024));
ApplicationContainer clientapp=client.Install(p2pn.Get(0));
clientapp.Start(Seconds(2.0));
clientapp.Stop(Seconds(10.0));

AnimationInterface anim("2.xml");
anim.SetConstantPosition(p2pn.Get(0),10.0,10.0);
anim.SetConstantPosition(csman.Get(0),20.0,20.0);
anim.SetConstantPosition(csman.Get(1),30.0,30.0);
anim.SetConstantPosition(csman.Get(2),40.0,40.0);
anim.SetConstantPosition(csman.Get(3),50.0,50.0);

Simulator::Run();
Simulator::Destroy();

return 0;

}
