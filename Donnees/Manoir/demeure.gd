extends Node3D

const NAMES = ["Grand vestibule","Bibliothèque","Salle à manger","Cuisine","Office","Jardin d’hiver","Salon de musique","Fumoir","Galerie des portraits","Buanderie","Palier des hôtes","Chambre bleue","Salle de bain","Cabinet de lecture","Archives","Salon de thé","Chambre de Chantal","Atelier de couture","Bureau","Observatoire"]
const FLOOR = 4.8
const GOLD = "ba955d"
const WOOD = "604033"
const DARK = "382a29"
const IVORY = "ddd1b4"
var game
var books: Array[Node3D]=[]
var places: Array[Vector3]=[]
var doors:Array[Node3D]=[]

func centre(i:int)->Vector3:
	return Vector3((i%5)*12,(i/10 as int)*FLOOR,(i%10/5 as int)*12)

func block(p:Vector3,s:Vector3,c:String,solid:=false):
	game.box(self,p,s,c,solid)

func piece(home:Node3D,p:Vector3,s:Vector3,c:String):
	return game.mesh(home,BoxMesh.new(),p,s,c)

func cylinder(p:Vector3,s:Vector3,c:String):
	return game.mesh(self,CylinderMesh.new(),p,s,c)

func sign_at(p:Vector3,words:String,size:float):
	var label:=Label3D.new()
	label.text=words
	label.font_size=40
	label.pixel_size=size
	label.modulate=Color("#edd297")
	add_child(label)
	label.position=p
	return label

func table(p:Vector3,w:float,h:float,d:float):
	block(p+Vector3.UP*(h-.06),Vector3(w,.12,d),WOOD,true)
	for x in [-1,1]:
		for z in [-1,1]:
			block(p+Vector3(x*(w/2-.12),(h-.12)/2,z*(d/2-.12)),Vector3(.13,h-.12,.13),DARK)

func chair(p:Vector3):
	table(p,.62,.46,.62)
	block(p+Vector3(0,.83,.27),Vector3(.59,.74,.08),WOOD)
	block(p+Vector3.UP*.48,Vector3(.54,.07,.52),"765353")

func cabinet(p:Vector3):
	block(p+Vector3.UP*.88,Vector3(2.8,1.76,.7),WOOD,true)
	for row in 3:
		for col in 2:
			var q:=p+Vector3((col-.5)*1.36,.34+row*.53,.37)
			block(q,Vector3(1.29,.47,.045),"795244")
			block(q+Vector3(0,.03,.04),Vector3(.22,.032,.065),GOLD)

func shelves(p:Vector3):
	block(p+Vector3(0,1.45,-.3),Vector3(3.1,2.9,.1),DARK)
	for x in [-1.5,1.5]:block(p+Vector3(x,1.45,0),Vector3(.1,2.9,.68),WOOD,true)
	for k in 5:
		block(p+Vector3.UP*(.12+k*.65),Vector3(3.12,.09,.69),WOOD,true)
		if k==4:continue
		for j in 11:
			if j==10 and k==2:continue
			var h:=.32+.038*((j*5+k)%7)
			var q:=p+Vector3(-1.3+j*.213,.17+k*.65+h/2,.07)
			block(q,Vector3(.17,h,.38),["70424a","54665c","9e784c","53455d"][(k+j)%4])
			block(q+Vector3(0,h*.31,.195),Vector3(.14,.017,.014),GOLD)

func piano(p:Vector3):
	# Upright cabinet, keyboard cheeks, fallboard, pedal rail and brass pedals.
	block(p+Vector3(0,.09,0),Vector3(2.1,.18,.79),DARK,true)
	block(p+Vector3(0,.79,-.12),Vector3(2,1.43,.53),"372924",true)
	block(p+Vector3(0,1.52,-.1),Vector3(2.13,.09,.65),WOOD)
	block(p+Vector3(0,1.22,.16),Vector3(1.8,.45,.056),"573a31")
	block(p+Vector3(0,.79,.35),Vector3(2.04,.14,.56),DARK,true)
	for side in [-1,1]:
		block(p+Vector3(side*.96,.41,.49),Vector3(.13,.82,.17),WOOD)
		block(p+Vector3(side*.96,.91,.38),Vector3(.12,.14,.5),WOOD)
	for i in 52:
		var x:float=-.877+i*.0344
		block(p+Vector3(x,.879,.409),Vector3(.0325,.04,.35),"f2e7cf")
		if i<51 and (i%7) not in [1,4]:
			block(p+Vector3(x+.017,.913,.351),Vector3(.018,.05,.215),"241e21")
	for i in 3:block(p+Vector3((i-1)*.12,.085,.43),Vector3(.055,.04,.22),GOLD)
	sign_at(p+Vector3(0,1.26,.194),"L A D E S S U S",.00065)
	table(p+Vector3(0,0,1.28),1.05,.5,.47)

func bed(p:Vector3):
	block(p+Vector3.UP*.27,Vector3(2.35,.54,3.35),WOOD,true)
	block(p+Vector3.UP*.6,Vector3(2.28,.22,3.23),IVORY)
	block(p+Vector3(0,.73,.5),Vector3(2.3,.12,2.18),"546878")
	block(p+Vector3(0,.85,-1.64),Vector3(2.45,1.7,.14),WOOD)
	for side in [-.55,.55]:game.orb(self,p+Vector3(side,.81,-1.1),Vector3(.92,.21,.52),"e1d2bc")

func tub(p:Vector3):
	block(p+Vector3.UP*.23,Vector3(2.25,.46,1.08),"b5babc",true)
	for side in [-1,1]:
		block(p+Vector3(side*1.06,.56,0),Vector3(.14,.45,1.1),IVORY)
		block(p+Vector3(0,.56,side*.49),Vector3(2.16,.45,.13),IVORY)
		cylinder(p+Vector3(side*.15,.86,-.51),Vector3(.065,.15,.065),GOLD)

func boundary(c:Vector3,side:Vector3,door:bool):
	var along:=Vector3(side.z,0,side.x)
	var mid:=c+side*6
	for h in [-1,1]:
		var length:=4.9 if door else 6.0
		var q:Vector3=mid+along*h*(6-length/2)
		block(q+Vector3.UP*2.22,Vector3(abs(along.x)*length+.14,4.44,abs(along.z)*length+.14),"80726b",true)
		for y in [.12,1.0,4.22]:
			block(q+Vector3.UP*y,Vector3(abs(along.x)*length+.22,.09,abs(along.z)*length+.22),WOOD)
	if door:
		make_door(mid,along)
		block(mid+Vector3.UP*3.67,Vector3(abs(along.x)*2.2+.18,1.56,abs(along.z)*2.2+.18),WOOD,true)

func build(g):
	game=g
	for i in 20:
		var c:=centre(i)
		if i==10:
			block(c+Vector3(1.5,-.1,0),Vector3(9,.2,12),"947358",true)
			block(c+Vector3(-4.5,-.1,5.15),Vector3(3,.2,1.7),"947358",true)
		else:block(c-Vector3.UP*.1,Vector3(12,.2,12),"947358",true)
		if i>=10:block(c+Vector3.UP*4.53,Vector3(12,.12,12),"a4978d")
		boundary(c,Vector3.RIGHT,i%5!=4)
		boundary(c,Vector3.BACK,i%10<5)
		if i%5==0:boundary(c,Vector3.LEFT,false)
		if i%10<5:boundary(c,Vector3.FORWARD,false)
		block(c+Vector3(3.3,2.1,-5.90),Vector3(3.1,.53,.08),DARK)
		sign_at(c+Vector3(3.3,2.1,-5.85),NAMES[i],.0024)
		var p:=c+Vector3(-3.5,0,-4.18)
		if i in [1,13,14]:p.z=c.z-5.57
		match i:
			1,13,14: shelves(p)
			6: piano(p)
			11,16: bed(p)
			12: tub(p)
			3,4,9:
				cabinet(p)
				block(p+Vector3(0,1.79,0),Vector3(3,.09,.85),"b4afa3")
				if i==3:
					for k in 4:cylinder(p+Vector3((k%2)*.49-.35,1.85,(k/2 as int)*.33-.17),Vector3(.26,.018,.26),"28292a")
					block(p+Vector3(0,.77,.42),Vector3(1.12,.72,.09),"303234")
			5:
				for k in 3:
					var q:=p+Vector3(k*1.5,0,0)
					cylinder(q+Vector3.UP*.36,Vector3(.66,.38,.66),"ac795b")
					for j in 6:game.orb(self,q+Vector3(.26*cos(j),1.08,.26*sin(j)),Vector3(.46,1.2,.44),"536f51")
			7,15: sofa(p)
			17,18: table(p,2.1,.91,1.05);chair(p+Vector3(0,0,1))
			19:
				cylinder(p+Vector3.UP*.68,Vector3(.19,.7,.19),GOLD)
				var scope=cylinder(p+Vector3.UP*1.55,Vector3(.28,.8,.28),DARK)
				scope.rotation.z=1.1
			10: cabinet(c+Vector3(3.6,0,3.6))
		# Search locations rise from physical furniture, behind or beside other pieces.
		var q:=c+Vector3(3.9 if i%3!=1 else -2.8,0,[-3.1,2.7,4.4][i%3])
		if i==0:table(q,1.65,.84,1.12)
		places.append(q+Vector3(.45,.843,-.2))
		if i in [5,7,8,15,17,18,19]:
			block(q+Vector3.UP*.27,Vector3(1.55,.54,.74),WOOD,true)
			block(q+Vector3.UP*.56,Vector3(1.6,.06,.78),GOLD)
			places[i]=q+Vector3(.48,.59,-.13)
		if i in [1,13,14]:places[i]=p+Vector3(1.22,.17+1.3,.19)
		if i in [3,4,9]:places[i]=p+Vector3(.95,1.84,-.12)
		if i in [11,16]:places[i]=p+Vector3(.79,.80,.94)
		if i==0:
			block(q+Vector3(.43,.93,-.08),Vector3(.49,.18,.42),DARK)
			for key in 3:
				cylinder(q+Vector3(.27+key*.15,1.04,-.04),Vector3(.085,.023,.085),GOLD)
			sign_at(q+Vector3(.43,.92,.14),"I   II   III",.0008)
		if i==12:
			var basin:=c+Vector3(3,0,-4)
			block(basin+Vector3.UP*.52,Vector3(.4,1.04,.37),IVORY,true)
			game.orb(self,basin+Vector3.UP*.98,Vector3(1.05,.27,.69),IVORY)
			game.orb(self,basin+Vector3.UP*1.09,Vector3(.7,.07,.43),"a5afaa")
			block(basin+Vector3(0,1.23,-.23),Vector3(.065,.33,.07),GOLD)
			block(basin+Vector3(0,1.37,-.12),Vector3(.065,.06,.25),GOLD)
		if i==12:places[i]=p+Vector3(1.05,.785,.22)
		if i==6:places[i]=p+Vector3(-.26,.50,1.28)
		var face:= -1 if i%10<5 else 1
		var wall:=c+Vector3(2.8,2.65,face*5.85)
		if i not in [0,10]:
			wall.x=c.x+(2.8 if face==1 else 0.0)
			block(wall,Vector3(2.72,2.13,.14),WOOD)
			block(wall-Vector3(0,0,face*.095),Vector3(2.52,1.94,.06),"768999")
			for off in [-.82,0,.82]:
				block(wall+Vector3(off,0,-face*.15),Vector3(.055,1.98,.06),GOLD)
			for side in [-1,1]:
				block(wall+Vector3(side*1.38,-.05,-face*.17),Vector3(.32,2.48,.24),"674856")
		if i in [2,15]:
			table(c+Vector3(0,0,2.6),3.1,.82,1.4)
			for off in [-1,0,1]:
				chair(c+Vector3(off,0,3.6))
				cylinder(c+Vector3(off,.835,2.9),Vector3(.33,.012,.33),IVORY)
		if i==8:
			for j in 3:
				var frame:=c+Vector3(-4.9+j*1.40,2.13,-5.885)
				block(frame,Vector3(1.31,1.62,.09),GOLD)
				block(frame+Vector3.BACK*.06,Vector3(1.16,1.45,.04),"443841")
				paint_portrait(frame,j)
		decorate_floor(c,i)
		var cam:=Camera3D.new()
		add_child(cam)
		cam.position=c+Vector3(4.8,3.65,4.8)
		cam.look_at(c+Vector3.UP)
		game.cameras.append(cam)
	for k in 25:
		var h:float=(k+1)*FLOOR/25
		block(Vector3(-4.5,h/2,-4.8+k*.38),Vector3(2.35,h,.38),WOOD)
	var ramp:=StaticBody3D.new()
	add_child(ramp)
	var col:=CollisionShape3D.new()
	var shape:=BoxShape3D.new()
	shape.size=Vector3(2.35,.14,10.64)
	col.shape=shape
	ramp.add_child(col)
	ramp.position=Vector3(-4.5,2.42,-.23)
	ramp.rotation.x=-atan2(FLOOR,9.5)
	game.relics.append(places[0])
	for j in 11:books.append(open_book(j))
	# Full-height supports close the stair volume underneath the smooth walking plane.
	for j in 24:
		var height:float=j*FLOOR/25
		if height>0:block(Vector3(-4.5,height/2,-4.8+j*.38),Vector3(2.33,height,.38),WOOD,true)
	block(Vector3(-3.05,FLOOR+.48,-.85),Vector3(.10,.96,9.9),WOOD,true)

func sofa(p:Vector3):
	block(p+Vector3.UP*.32,Vector3(2.65,.64,.98),"54695e",true)
	block(p+Vector3(0,.83,-.43),Vector3(2.66,.83,.18),"45584e")
	for x in [-1.24,1.24]:block(p+Vector3(x,.61,0),Vector3(.22,.55,1.02),WOOD)
	for x in [-.57,.57]:block(p+Vector3(x,.68,.04),Vector3(1.07,.15,.78),"738477")

func make_door(mid:Vector3,along:Vector3):
	var frame:=Node3D.new()
	add_child(frame)
	frame.position=mid
	if along.z!=0:frame.rotation.y=PI/2
	var slab:=StaticBody3D.new()
	var hinge:=Node3D.new()
	frame.add_child(hinge)
	hinge.position.x=-1.04
	hinge.add_child(slab)
	slab.position.x=1.04
	slab.collision_layer=2
	var shape:=BoxShape3D.new()
	shape.size=Vector3(2.08,2.86,.13)
	var collider:=CollisionShape3D.new()
	slab.add_child(collider)
	collider.shape=shape
	collider.position.y=1.43
	piece(slab,collider.position,shape.size,WOOD)
	for side in [-1,1]:
		for y in [.73,2.06]:piece(slab,Vector3(0,y,side*.08),Vector3(1.72,1.03,.04),DARK)
		piece(slab,Vector3(.74,1.22,side*.14),Vector3(.21,.055,.12),GOLD)
	frame.set_meta("open",false)
	doors.append(frame)

func set_door(frame:Node3D,opened:bool):
	frame.set_meta("open",opened)
	var hinge:=frame.get_child(0) as Node3D
	var side:=frame.to_local(game.player.global_position).z
	if not is_zero_approx(hinge.rotation.y) and opened:return
	hinge.rotation.y=(PI/2 if side>=0 else -PI/2) if opened else 0.0

func nearby_door(pos:Vector3,reach:float)->Node3D:
	for door in doors:
		if door.position.distance_to(pos)<reach:return door
	return null

func open_book(index:int)->Node3D:
	var book:=Node3D.new()
	add_child(book)
	for side in [-1,1]:
		var half:=Node3D.new()
		book.add_child(half)
		half.rotation.z=side*.11
		piece(half,Vector3(side*.112,.015,0),Vector3(.237,.027,.34),"6a3333")
		piece(half,Vector3(side*.112,.044,0),Vector3(.22,.036,.32),"dec279")
		for j in 9:
			piece(half,Vector3(side*.112,.064,-.115+j*.025),Vector3(.145-(j%3)*.016,.002,.003),"8a693e")
	piece(book,Vector3(0,.066,.04),Vector3(.012,.004,.33),"973b37")
	book.rotation.y=.28*index
	return book

func hide_books():
	var sites=[1,4,7,8,9,11,12,13,14,17,3,5,6,15,16,18,19]
	sites.shuffle()
	game.relics.resize(1)
	for j in books.size():
		books[j].visible=j<game.digits.size()
		if books[j].visible:
			books[j].position=places[sites[j]]
			game.relics.append(books[j].position)

var grain:ImageTexture
func wood_texture()->ImageTexture:
	if grain:return grain
	var img:=Image.create_empty(256,256,false,Image.FORMAT_RGB8)
	for y in 256:
		for x in 256:
			var wave:=sin(TAU*x/256)
			var line:=cos(TAU*(y*24.0/256+.26*wave+.12*sin(TAU*(y+x)/256)))
			var v:=.84+.065*line+.065*sin(line*4+TAU*y/256)
			if y%32<=1 or (x+(y/32 as int)*67)%256<=1:v*=.76
			img.set_pixel(x,y,Color(v,v*.98,v*.95))
	img.generate_mipmaps()
	grain=ImageTexture.create_from_image(img)
	return grain

var canvas:StandardMaterial3D
func paint_portrait(frame:Vector3,index:int):
	if not canvas:
		var raw:=FileAccess.get_file_as_bytes("res://portrait.bgra")
		var image:=Image.create_from_data(427,640,false,Image.FORMAT_RGBA8,raw)
		var cropped:=image.get_region(Rect2i(115,0,195,228))
		for y in cropped.get_height():
			for x in cropped.get_width():
				var pixel:=cropped.get_pixel(x,y)
				var paper:=Color(.22,.15,.13)
				var ink:=Color(pixel.b*.92,pixel.g*.79,pixel.r*.65)
				cropped.set_pixel(x,y,paper*(1.-pixel.a)+ink)
		canvas=StandardMaterial3D.new()
		canvas.albedo_texture=ImageTexture.create_from_image(cropped)
	var painting:=MeshInstance3D.new()
	var plane:=QuadMesh.new()
	plane.size=Vector2(1.16,1.45)
	painting.mesh=plane
	var varnish:=canvas.duplicate() as StandardMaterial3D
	varnish.albedo_color=[Color.WHITE,Color(.83,.91,.88),Color(.95,.83,.73)][index]
	painting.material_override=varnish
	add_child(painting)
	painting.position=frame+Vector3.BACK*.09

func decorate_floor(c:Vector3,i:int):
	if i in [3,4,9,12]:
		for x in 8:
			for z in 8:
				var tile:="95978b" if (x+z)%2 else "c4bdab"
				block(c+Vector3(-5.25+1.5*x,.004,-5.25+1.5*z),Vector3(1.48,.009,1.48),tile)
	elif i!=10:
		var tone:String=["733b47","335952","80563a","4a4a69"][i%4]
		block(c+Vector3.UP*.006,Vector3(3.16,.015,5.36),GOLD)
		block(c+Vector3.UP*.016,Vector3(3.02,.012,5.22),tone)
		for end in [-1,1]:block(c+Vector3(0,.027,2.38*end),Vector3(2.77,.008,.042),GOLD)
	if i in [7,11,15,16,18]:
		var lamp:=c+Vector3(4.65,0,-3.05)
		cylinder(lamp+Vector3.UP*.09,Vector3(.5,.09,.5),DARK)
		cylinder(lamp+Vector3.UP*.84,Vector3(.054,.8,.054),GOLD)
		var shade:=CylinderMesh.new()
		shade.top_radius=.19
		shade.bottom_radius=.39
		shade.height=.44
		game.mesh(self,shade,lamp+Vector3.UP*1.7,Vector3.ONE,"e0bd8b")