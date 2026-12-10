#require '/usr/local/openstudio-3.11.0/Ruby/openstudio'

include OpenStudio::Model

m = Model.new

atu = AirTerminalSingleDuctConstantVolumeNoReheat.new(m, m.alwaysOnDiscreteSchedule)
atu.setName('ATU CV NoReheat 1')
atu.setMaximumAirFlowRate(0.5)

a = AirLoopHVAC.new(m)
z = ThermalZone.new(m)
a.addBranchForZone(z, atu)

m.save('test_vt_AirTerminalSingleDuctConstantVolumeNoReheat.osm', true)
