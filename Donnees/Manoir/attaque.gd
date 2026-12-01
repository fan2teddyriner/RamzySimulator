extends Node3D

var game
var neck:=Node3D.new()
var jaw:=Node3D.new()
var body:=Node3D.new()
var camera:=Camera3D.new()
var key_light:=SpotLight3D.new()
var eyelids:Array[Node3D]=[]
var locks:Array[Node3D]=[]
var shoulders:Array[Node3D]=[]
var scream:=AudioStreamPlayer.new()
var clock:=0.0
var cried:=false
var spoken:=false
var farewell:=AudioStreamPlayer.new()

func joint(parent:Node3D,at:Vector3)->Node3D:
	var pivot:=Node3D.new()
	parent.add_child(pivot)
	pivot.position=at
	return pivot

func oval(parent:Node3D,at:Vector3,size:Vector3,color:String):
	return game.orb(parent,at,size,color)

func start(g):
	game=g
	# Isolated camera set so nearby walls cannot cut through the close-up.
	position=Vector3(0,100,0)
	add_child(camera)
	camera.current=true
	camera.fov=53
	var gloom:=Environment.new()
	gloom.background_mode=Environment.BG_COLOR
	gloom.background_color=Color("#080710")
	gloom.ambient_light_source=Environment.AMBIENT_SOURCE_COLOR
	gloom.ambient_light_color=Color("#493b50")
	gloom.ambient_light_energy=.25
	camera.environment=gloom
	for node in game.get_children():
		if node is DirectionalLight3D:node.visible=false
	camera.near=.025
	add_child(body)
	body.add_child(neck)
	neck.position.y=.34
	oval(body,Vector3(0,-.25,-.05),Vector3(.89,1,.48),"28212a")
	for side in [-1,1]:
		var collar=oval(body,Vector3(side*.17,.17,.16),Vector3(.24,.43,.1),"372b34")
		collar.rotation.z=side*-.52
		for n in 5:
			oval(body,Vector3(side*n*.033,.08+n*n*.005,.205),Vector3(.045,.036,.035),"ba955d")
		var arm:=joint(body,Vector3(side*.38,.08,0))
		shoulders.append(arm)
		oval(arm,Vector3(side*.06,-.14,.08),Vector3(.22,.45,.22),"302630")
		oval(arm,Vector3(side*.07,-.31,.22),Vector3(.16,.23,.32),"c69788")
		for finger in 5:
			var claw=oval(arm,Vector3(side*(.01+finger*.032),-.33,.39),Vector3(.031,.041,.20-absf(finger-2)*.025),"d2a292")
			claw.rotation.y=side*(finger-2)*.15
	oval(neck,Vector3(0,.09,-.055),Vector3(.57,.72,.47),"b99565")
	oval(neck,Vector3(0,.1,.055),Vector3(.46,.54,.40),"d6aa9a")
	oval(neck,Vector3(0,.062,.245),Vector3(.067,.127,.089),"c59987")
	for side in [-1,1]:
		var cheek=oval(neck,Vector3(side*.141,.059,.171),Vector3(.13,.08,.069),"bd8e80")
		cheek.rotation.z=side*.18
		oval(neck,Vector3(side*.097,.134,.226),Vector3(.111,.078,.052),"f3e4cc")
		oval(neck,Vector3(side*.094,.134,.251),Vector3(.042,.054,.014),"7f9074")
		oval(neck,Vector3(side*.094,.134,.26),Vector3(.018,.039,.007),"20181c")
		oval(neck,Vector3(side*.094-.008,.147,.266),Vector3(.011,.012,.005),"fff7df")
		eyelids.append(oval(neck,Vector3(side*.097,.163,.231),Vector3(.115,.035,.032),"c29787"))
		var brow=oval(neck,Vector3(side*.102,.202,.216),Vector3(.13,.026,.026),"70574b")
		brow.rotation.z=side*.27
		for k in 5:
			var strand=oval(neck,Vector3(side*(.182+.018*k),.09-k*.018,.145-k*.051),Vector3(.106,.46+k*.028,.09),"d8ba82" if k%2 else "b29871")
			strand.rotation.z=side*.14
			locks.append(strand)
	var fringe=oval(neck,Vector3(-.043,.292,.145),Vector3(.38,.14,.14),"e2c695")
	fringe.rotation.z=.32
	oval(neck,Vector3(0,-.049,.191),Vector3(.219,.176,.135),"371921")
	neck.add_child(jaw)
	jaw.position=Vector3(0,.006,.16)
	oval(jaw,Vector3(0,-.074,.028),Vector3(.24,.18,.16),"c19485")
	oval(jaw,Vector3(0,-.048,.103),Vector3(.209,.16,.062),"451c24")
	oval(jaw,Vector3(0,-.095,.131),Vector3(.144,.041,.023),"914a52")
	for k in 8:
		var x:float=(k-3.5)*.022
		oval(neck,Vector3(x,.006+absf(x)*.12,.277-absf(x)*.23),Vector3(.023,.034,.021),"e8d6b7")
		oval(jaw,Vector3(x,-.105,.137-absf(x)*.14),Vector3(.021,.026,.02),"decdac")
	add_child(key_light)
	key_light.position=Vector3(-.65,.46,.28)
	key_light.look_at(global_position+Vector3(0,0,-1))
	key_light.light_color=Color("#d1d5e5")
	key_light.light_energy=2
	key_light.spot_range=6
	key_light.spot_angle=46
	add_child(scream)
	scream.stream=AudioStreamWAV.load_from_file(ProjectSettings.globalize_path("res://capture.wav"))
	add_child(farewell)
	farewell.stream=AudioStreamMP3.load_from_file(ProjectSettings.globalize_path("res://voix/Au revoir mon ami.mp3"))
	pose(0)

func pose(t:float):
	var lunge:=smoothstep(.28,.59,t)
	var recoil:=smoothstep(.60,.91,t)
	var reach:=smoothstep(.19,.56,t)
	body.position=Vector3(.13*(1-lunge)+.019*sin(t*19)*recoil,-.34-.09*lunge,lerpf(-2.04,-.83,lunge)-.115*recoil)
	neck.rotation.z=lerpf(-.28,.095,lunge)+.035*sin(t*32)*recoil
	neck.rotation.x=lerpf(-.17,.16,lunge)
	jaw.rotation.x=lerpf(0,.24,reach)
	jaw.position.y=.006-.030*reach+.011*sin(t*38)*recoil
	for i in eyelids.size():eyelids[i].position.y=.147+.037*reach
	for i in locks.size():locks[i].rotation.x=.15*sin(t*14+i*.25)*reach
	for i in shoulders.size():
		shoulders[i].rotation.x=-1.18*reach
		shoulders[i].rotation.z=(1 if i==0 else -1)*(.17+.38*reach)
	camera.rotation.z=.031*sin(t*45)*recoil*exp(-3*maxf(t-.68,0))
	key_light.light_energy=2+.7*lunge

func _process(dt):
	clock+=dt
	pose(clock)
	if clock>=.32 and not cried:
		cried=true
		scream.play()
	if clock>=.94 and not spoken:
		spoken=true
		farewell.play()
	if spoken and clock>=1.02+farewell.stream.get_length():get_tree().quit(43)
