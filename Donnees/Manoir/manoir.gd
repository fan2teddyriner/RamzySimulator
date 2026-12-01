extends Node3D

var house = preload("res://demeure.gd").new()
var night := 1
var integrated := false
var player := CharacterBody3D.new()
var eyes := Camera3D.new()
var hostess := Node3D.new()
var cameras: Array[Camera3D] = []
var relics: Array[Vector3] = []
var digits := [1,2,3]
var found := [false,false,false]

var camera_id := -1
var elapsed := 0.0
var shield := 12.0
var shielding := false
var unlocked := false
var entered := ""
var mode := "intro"
var hud := Label.new()
var prompt := Label.new()
var panel := ColorRect.new()
var title := Label.new()
var arms: Array[Node3D] = []
var materials := {}
var speech := AudioStreamPlayer3D.new()
var lines:Array[AudioStreamMP3]=[]
var remaining:Array[int]=[]
var speech_delay:=0.0
var music := AudioStreamPlayer.new()

func mesh(parent: Node3D, shape: PrimitiveMesh, at: Vector3, size: Vector3, color: String) -> MeshInstance3D:
	var item := MeshInstance3D.new()
	item.mesh = shape
	if not materials.has(color):
		var mat := StandardMaterial3D.new()
		mat.albedo_color = Color(color)
		mat.roughness = .48 if color in ["ba955d","372924","f2e7cf"] else .83
		mat.metallic = .72 if color=="ba955d" else 0.0
		if color in ["947358","604033","382a29","795244","573a31","674b56","372924"]:
			mat.albedo_texture = house.wood_texture()
			mat.uv1_triplanar = true
			mat.uv1_world_triplanar = true
		materials[color] = mat
	item.material_override = materials[color]
	parent.add_child(item)
	item.position = at
	item.scale = size
	return item

func box(parent: Node3D, at: Vector3, size: Vector3, color: String, solid := false):
	mesh(parent,BoxMesh.new(),at,size,color)
	if solid:
		var body := StaticBody3D.new()
		var collision := CollisionShape3D.new()
		var shape := BoxShape3D.new()
		shape.size = size
		collision.shape = shape
		add_child(body)
		body.position = at
		body.add_child(collision)

func orb(parent: Node3D, at: Vector3, size: Vector3, color: String):
	return mesh(parent,SphereMesh.new(),at,size,color)

func _ready():
	var track := AudioStreamWAV.load_from_file(ProjectSettings.globalize_path("res://nocturne.wav"))
	if track:
		track.loop_mode = AudioStreamWAV.LOOP_FORWARD
		track.loop_end = int(track.get_length()*track.mix_rate)
		music.stream = track
		add_child(music)
		music.play()
	for arg in OS.get_cmdline_user_args():
		if arg.begins_with("night="):
			night = clampi(int(arg.substr(6)),1,5)
			integrated = true
	var light := DirectionalLight3D.new()
	add_child(light)
	light.rotation_degrees = Vector3(-58,-25,0)
	light.light_color = Color("#d8d4ff")
	var env := Environment.new()
	env.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	env.ambient_light_color = Color("#c7badd")
	env.ambient_light_energy = 0.65
	var world := WorldEnvironment.new()
	world.environment = env
	add_child(world)
	add_child(house)
	house.build(self)
	add_child(player)
	var col := CollisionShape3D.new()
	var capsule := CapsuleShape3D.new()
	capsule.radius=.3
	capsule.height=1.7
	col.shape=capsule
	col.position.y=.86
	player.add_child(col)
	player.add_child(eyes)
	eyes.position.y=1.6
	eyes.current=true
	add_child(hostess)
	hostess.add_child(speech)
	speech.position.y=1.72
	speech.unit_size=2.8
	speech.max_distance=0.0
	speech.volume_db=1
	var listener:=AudioListener3D.new()
	eyes.add_child(listener)
	listener.make_current()
	for i in range(11,22):
		lines.append(AudioStreamMP3.load_from_file(ProjectSettings.globalize_path("res://voix/%d.mp3"%i)))
	character()
	var layer := CanvasLayer.new()
	add_child(layer)
	layer.add_child(hud)
	hud.position=Vector2(22,18)
	layer.add_child(prompt)
	prompt.position=Vector2(22,100)
	layer.add_child(panel)
	panel.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	panel.color=Color(.05,.035,.085,.84)
	panel.add_child(title)
	title.position=Vector2(55,90)
	title.add_theme_font_size_override("font_size",23)
	reset()
	mode="intro"
	Input.mouse_mode=Input.MOUSE_MODE_VISIBLE
	menu("Le Manoir de Chantal Ladessus","Cherche les livres ouverts aux pages dorées dans les vingt pièces.\nLe grand escalier du vestibule conduit aux chambres.\nEntre le code au pupitre du vestibule et survis jusqu’à six heures.\n\nZQSD / WASD · déplacer     Souris · regarder     E · examiner\nC · caméras     Tab · caméra suivante     Espace maintenu · protection\nÉchap · pause     Entrée · commencer")

func character():
	var dress:=CylinderMesh.new()
	dress.top_radius=.23
	dress.bottom_radius=.52
	dress.height=1.25
	mesh(hostess,dress,Vector3.UP*.7,Vector3.ONE,"493451")
	orb(hostess,Vector3.UP*1.42,Vector3(.65,.65,.4),"292333")
	orb(hostess,Vector3(0,1.92,.035),Vector3(.56,.69,.49),"ddbf86")
	orb(hostess,Vector3(0,1.92,-.10),Vector3(.43,.54,.37),"e4bcae")
	var fringe=orb(hostess,Vector3(-.05,2.10,-.22),Vector3(.45,.16,.16),"e5c88b")
	fringe.rotation.z=.28
	for side in [-1,1]:
		orb(hostess,Vector3(side*.093,1.95,-.269),Vector3(.073,.041,.024),"374345")
		arms.append(orb(hostess,Vector3(side*.32,1.26,0),Vector3(.18,.66,.19),"332738"))
	orb(hostess,Vector3(0,1.56,-.18),Vector3(.27,.075,.055),"dfb866")

func reset():
	digits.resize(2*night+1)
	for j in digits.size():digits[j]=1+j%3
	digits.shuffle()
	house.hide_books()
	speech.stop()
	speech_delay=0
	remaining.clear()
	found.resize(digits.size())
	found.fill(false)
	player.position=house.centre(0)
	player.rotation.y=0
	eyes.rotation.x=0
	camera_id=-1
	eyes.current=true
	hostess.position=house.centre([4,7,9,14,19].pick_random())
	hunt_target=-1
	hunt_path.clear()
	for door in house.doors:house.set_door(door,false)
	player.collision_mask=3

	shield=12
	shielding=false
	elapsed=0
	entered=""
	unlocked=false
	mode="play"
	panel.visible=false
	Input.mouse_mode=Input.MOUSE_MODE_CAPTURED

func menu(top:String,body:String):
	panel.visible=true
	title.text=top+"\n\n"+body
	Input.mouse_mode=Input.MOUSE_MODE_VISIBLE

func _input(ev):
	if mode=="caught":return
	if ev is InputEventMouseMotion and mode=="play" and camera_id<0:
		player.rotate_y(-ev.relative.x*.0024)
		eyes.rotation.x=clampf(eyes.rotation.x-ev.relative.y*.0024,-1.3,1.3)
	if not(ev is InputEventKey and ev.pressed and not ev.echo):return
	var key=ev.keycode
	if mode!="play":
		if key==KEY_ENTER:
			if mode=="dawn":
				if integrated or night==5:get_tree().quit(41)
				else:
					night+=1
					reset()
			elif mode=="pause":
				mode="play"
				panel.visible=false
				Input.mouse_mode=Input.MOUSE_MODE_CAPTURED
			else:reset()
		elif key==KEY_ESCAPE:
			get_tree().quit(42)
		return
	if key==KEY_ESCAPE:
		mode="pause"
		menu("Pause","Entrée · reprendre     Échap · quitter le manoir")
	elif key==KEY_C or (key==KEY_TAB and camera_id>=0):
		camera_id=(camera_id+1)%cameras.size() if camera_id<0 or key==KEY_TAB else -1
		if camera_id<0:eyes.current=true
		else:cameras[camera_id].current=true
	elif camera_id<0:
		if key==KEY_E or ev.physical_keycode==KEY_E:
			var door=house.nearby_door(player.position,1.95)
			if door:
				var local:Vector3=door.to_local(player.global_position)
				var opened:bool=door.get_meta("open")
				if not opened or absf(local.z)>.45 or absf(local.x)>1.4:
					house.set_door(door,not opened)
				return
		var i=near_relic()
		if key==KEY_E and i>0:found[i-1]=true
		if i==0 and not found.has(false) and key>=KEY_1 and key<=KEY_3:
			entered+=str(key-KEY_0)
			if entered.length()==digits.size():
				unlocked=unlocked or entered=="".join(digits)
				entered=""

func near_relic()->int:
	for i in relics.size():
		var target:=relics[i]+Vector3.UP*.09
		var delta:=target-eyes.global_position
		if delta.length()>2.15:continue
		if i==0:return i
		if -eyes.global_basis.z.dot(delta.normalized())<.84:continue
		var ray:=PhysicsRayQueryParameters3D.create(eyes.global_position,target)
		ray.exclude=[player.get_rid()]
		if get_world_3d().direct_space_state.intersect_ray(ray).is_empty():return i
	return -1

func _physics_process(dt):
	if mode!="play":return
	elapsed+=dt
	shielding=Input.is_key_pressed(KEY_SPACE) and shield>0.06
	shield=clampf(shield+(-1.0 if shielding else .18)*dt,0,12)
	var move=Input.get_vector("ui_left","ui_right","ui_up","ui_down")
	move+=Vector2(int(Input.is_physical_key_pressed(KEY_D))-int(Input.is_physical_key_pressed(KEY_A)),int(Input.is_physical_key_pressed(KEY_S))-int(Input.is_physical_key_pressed(KEY_W)))
	var dir=player.basis*Vector3(move.x,0,move.y).normalized()
	player.velocity=dir*7.6 if camera_id<0 and not shielding else Vector3.ZERO
	player.velocity.y=-1
	player.move_and_slide()
	hunt(dt)
	for j in arms.size():arms[j].rotation.x=sin(elapsed*4+j*PI)*.25
	var distance=player.position.distance_to(hostess.position)
	var sight:=PhysicsRayQueryParameters3D.create(hostess.position+Vector3.UP,player.position+Vector3.UP,3)
	sight.exclude=[player.get_rid()]
	var eye_delta:=eyes.global_position-(hostess.global_position+Vector3.UP*1.72)
	var visible_player:=false
	if distance<=30.0 and -hostess.global_basis.z.dot(eye_delta.normalized())>=cos(deg_to_rad(55.0)):
		var view_ray:=PhysicsRayQueryParameters3D.create(hostess.global_position+Vector3.UP*1.72,eyes.global_position,3)
		view_ray.exclude=[player.get_rid()]
		visible_player=get_world_3d().direct_space_state.intersect_ray(view_ray).is_empty()
	if distance>=1.15:
		speech_delay=maxf(0,speech_delay-dt)
		if visible_player and not speech.playing and speech_delay<=0:
			if remaining.is_empty():
				for n in lines.size():remaining.append(n)
				remaining.shuffle()
			speech.stream=lines[remaining.pop_back()]
			speech.play()
			speech_delay=speech.stream.get_length()+randf_range(5,9)
	if distance<1.15 and not shielding and get_world_3d().direct_space_state.intersect_ray(sight).is_empty():
		mode="caught"
		show_scare()
	elif near_relic()==0 and unlocked and elapsed>=60:
		mode="dawn"
		menu("Le jour se lève." if night<5 else "Tu as survécu aux cinq nuits.","Entrée · continuer")
	var notes:=PackedStringArray()
	for j in digits.size():notes.append(str(digits[j]) if found[j] else "—")
	hud.text="NUIT %d / 5     %02d h     Protection %d s\nCarnet  %d/%d    %s"%[night,mini(6,int(elapsed/10)),ceili(shield),found.count(true),digits.size(),"   ".join(notes)]
	var i=near_relic()
	prompt.text="CAM %d · %s   |   Tab · changer   C · revenir"%[camera_id+1,house.NAMES[camera_id]] if camera_id>=0 else ""
	if camera_id<0 and i>0:prompt.text="Livre %s   ·   E pour lire les pages dorées"%i
	if camera_id<0 and i==0:prompt.text="Sceau ouvert · rejoindre ce pupitre à 06 h" if unlocked else "Pupitre · Livres dans l’ordre du carnet     Touches 1 à 3   "+entered
	var door=house.nearby_door(player.position,1.95)
	if camera_id<0 and door:prompt.text="E · refermer la porte" if door.get_meta("open") else "E · ouvrir la porte"
	if distance<3:prompt.text+="\nDes pas tout près…"
var hunt_grid:=AStar3D.new()
var hunt_path:=PackedVector3Array()
var hunt_target:=-1
var path_index:=0
var door_wait:=0.0

func build_hunt_grid():
	var space=get_world_3d().direct_space_state
	var query:=PhysicsShapeQueryParameters3D.new()
	var capsule:=BoxShape3D.new()
	capsule.size=Vector3(.68,1.48,.68)
	query.shape=capsule
	query.collision_mask=1
	query.exclude=[player.get_rid()]
	var nodes:={}
	for level in 2:
		for x in range(-5,54):
			for z in range(-5,18):
				var y:=level*4.8
				if x<=-4 and z<5 and z>=-5:
					if level==1:continue
					y=clampf((z+5.0)*4.8/9.5,0,4.8)
				var pt:=Vector3(x,y,z)
				query.transform=Transform3D(Basis.IDENTITY,pt+Vector3.UP*.99)
				if not space.intersect_shape(query,1).is_empty():continue
				var id:=hunt_grid.get_available_point_id()
				hunt_grid.add_point(id,pt)
				nodes[Vector3i(x,level,z)]=id
	for cell:Vector3i in nodes:
		var id:int=nodes[cell]
		for offset in [Vector3i.RIGHT,Vector3i.BACK]:
			for floor_id in 2:
				var dest:=Vector3i(cell.x+offset.x,floor_id,cell.z+offset.z)
				if not nodes.has(dest):continue
				var next:int=nodes[dest]
				if hunt_grid.get_point_position(id).distance_to(hunt_grid.get_point_position(next))<1.24:
					hunt_grid.connect_points(id,next)

	# The narrow staircase needs a centreline. Its treads are finer than the room grid.
	var foot:=hunt_grid.get_closest_point(Vector3(-2,0,-5))
	var landing:=hunt_grid.get_closest_point(Vector3(-4,FLOOR_HEIGHT,5))
	var last:=foot
	for step in 22:
		var t:=clampf((step-1)/20.0,0,1)
		var pos:=Vector3(-4.5,t*FLOOR_HEIGHT,lerpf(-5.35,4.9,t))
		if step==0:pos=Vector3(-3.1,0,-5.35)
		var id:=hunt_grid.get_available_point_id()
		hunt_grid.add_point(id,pos)
		hunt_grid.connect_points(last,id)
		last=id
	hunt_grid.connect_points(last,landing)

const FLOOR_HEIGHT=4.8
func hunt(dt:float):
	if hunt_grid.get_point_count()==0:build_hunt_grid()
	var goal:=hunt_grid.get_closest_point(player.position)
	if goal<0:return
	if goal!=hunt_target or hunt_path.is_empty():
		var start:=hunt_grid.get_closest_point(hostess.position)
		hunt_path=hunt_grid.get_point_path(start,goal)
		path_index=0
		hunt_target=goal
	if hunt_path.is_empty():return
	var aim:=hunt_path[path_index]
	if hostess.position.distance_to(aim)<.16:
		if path_index<hunt_path.size()-1:path_index+=1
		aim=hunt_path[path_index]
		if path_index==hunt_path.size()-1 and hostess.position.distance_to(aim)<.18:aim=player.position
	var door=house.nearby_door(hostess.position,1.3)
	if door and not door.get_meta("open"):
		door_wait+=dt
		if door_wait<.55:return
		house.set_door(door,true)
		door_wait=0
	var flat:=Vector3(aim.x,hostess.position.y,aim.z)
	if flat.distance_to(hostess.position)>.02:hostess.look_at(flat)
	hostess.position=hostess.position.move_toward(aim,(5.1+.32*night)*dt)

func show_scare():
	speech.stop()
	music.stop()
	hud.hide()
	prompt.hide()
	panel.hide()
	var attack=preload("res://attaque.gd").new()
	add_child(attack)
	attack.start(self)

func _notification(what):
	if what==NOTIFICATION_WM_CLOSE_REQUEST and mode=="caught":
		get_tree().quit(43)
