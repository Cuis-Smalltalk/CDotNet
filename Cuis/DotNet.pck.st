'From Cuis7.7 [latest update: #7813] on 28 January 2026 at 5:01:32 pm'!
'Description '!
!provides: 'DotNet' 1 9!
!requires: 'FFI' 1 58 nil!
SystemOrganization addCategory: #DotNet!
SystemOrganization addCategory: #'DotNet-Core'!


!classDefinition: #DotNETTypeCodes category: #'DotNet-Core'!
SharedPool subclass: #DotNETTypeCodes
	instanceVariableNames: ''
	classVariableNames: 'InteropBoolean InteropByte InteropChar InteropDBNull InteropDateTime InteropDecimal InteropDouble InteropEmpty InteropExceptionWrapper InteropInt16 InteropInt32 InteropInt64 InteropObject InteropSByte InteropSingle InteropString InteropUInt16 InteropUInt32 InteropUInt64'
	poolDictionaries: ''
	category: 'DotNet-Core'!
!classDefinition: 'DotNETTypeCodes class' category: #'DotNet-Core'!
DotNETTypeCodes class
	instanceVariableNames: ''!

!classDefinition: #DotNETInteropHandle category: #'DotNet-Core'!
ExternalObject subclass: #DotNETInteropHandle
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'DotNet-Core'!
!classDefinition: 'DotNETInteropHandle class' category: #'DotNet-Core'!
DotNETInteropHandle class
	instanceVariableNames: ''!

!classDefinition: #CtoNET category: #'DotNet-Core'!
ExternalLibrary subclass: #CtoNET
	instanceVariableNames: ''
	classVariableNames: 'Current'
	poolDictionaries: ''
	category: 'DotNet-Core'!
!classDefinition: 'CtoNET class' category: #'DotNet-Core'!
CtoNET class
	instanceVariableNames: ''!

!classDefinition: #DotNETInteropData category: #'DotNet-Core'!
ExternalStructure subclass: #DotNETInteropData
	instanceVariableNames: ''
	classVariableNames: 'InteroTypeCodes'
	poolDictionaries: 'DotNETTypeCodes'
	category: 'DotNet-Core'!
!classDefinition: 'DotNETInteropData class' category: #'DotNet-Core'!
DotNETInteropData class
	instanceVariableNames: ''!


!DotNETTypeCodes class methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 16:03:25'!
initialize
	"
	DotNETTypeCodes initialize
	"
		InteropEmpty := 0.
		InteropObject := 1.
		InteropDBNull := 2.
		InteropBoolean := 3.
		InteropChar := 4.
		InteropSByte := 5.
		InteropByte := 6.
		InteropInt16 := 7.
		InteropUInt16 := 8.
		InteropInt32 := 9.
		InteropUInt32 := 10.
		InteropInt64 := 11.
		InteropUInt64 := 12.
		InteropSingle := 13.
		InteropDouble := 14.
		InteropDecimal := 15.
		InteropDateTime := 16.
		InteropString := 18.
		InteropExceptionWrapper := 27.! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 15:30:44'!
Construct: type argCount: argCount args: args result: result
	"void Construct(InteropHandle type, int argCount, InteropData *args, InteropData *result)"
	<cdecl: void 'Construct' (void* int32 void* void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 17/Dec/2025 12:05:46'!
FreeGCHandle: aHandle
	"void FreeGCHandle(InteropHandle handle)"
	<cdecl: void 'FreeGCHandle' (void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 17/Dec/2025 12:06:07'!
FreeHGlobal: data
	"void FreeHGlobal(void* data)"
	<cdecl: void 'FreeHGlobal' (void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 15/Dec/2025 15:01:15'!
InitHostingDotNETCore
	<cdecl: bool 'InitHostingDotNETCore' ()>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 15/Dec/2025 15:01:28'!
InitHostingDotNETFramework
	<cdecl: bool 'InitHostingDotNETFramework' ()>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 16:22:36'!
ObjectToString: object
	"char16_t* ObjectToString(InteropData *object)"
	<cdecl: void* 'ObjectToString' (void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 15:28:42'!
Send: selector receiver: receiver argCount: argCount args: args result: result
	"void Send(const char16_t *selector, InteropHandle receiver, int argCount, InteropData *args, InteropData *result)"
	<cdecl: void 'Send' (void* void* int32 void* void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 15:30:00'!
SendCasting: selector type: aType receiver: receiver argCount: argCount args: args result: result
	"void SendCasting(const char16_t *selector, InteropHandle aType, InteropHandle aReceiver, int argCount, InteropData *args, InteropData *result)"
	<cdecl: void 'SendCasting' (void* void* void* int32 void* void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:00:00'!
SendStatic: selector type: aType argCount: argCount args: args result: result
	"void SendStatic(const char16_t *selector, InteropHandle aType, int argCount, InteropData *args, InteropData *result)"
	<cdecl: void 'SendStatic' (void* void* int32 void* void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 15:29:20'!
SetLogging: detail
	"void SetLogging(int detail)"
	<cdecl: void 'SetLogging' (int32)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:20:59'!
Started
	"bool Started()"
	<cdecl: bool 'Started' ()>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 15:52:34'!
TypeNamed: name_
	"InteropHandle TypeNamed(const char16_t* name)"
	<cdecl: void* 'TypeNamed' (void*)>
	^self externalCallFailed! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:10:19'!
isCore
	^self shouldBeImplemented! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:10:23'!
isFramework
	^self shouldBeImplemented! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 16:55:56'!
objectToString: anInteropData
	| external string |
	external := self ObjectToString: anInteropData getHandle.
	string := external getHandle utf16StringAt: 1 maxLength: nil stopAtNull: true.
	self FreeHGlobal: external getHandle.
	^string! !

!CtoNET methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 17:14:09'!
started
	^true! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 08:59:24'!
current
	^Current! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:18:55'!
initClassCachedState
	Current ifNil: [^self].
	Current = #core ifTrue: [^self startUpCore].
	Current = #framework ifTrue: [^self startUpFramework].
	('unrecognized .net version: ', Current printString) print.
	Current := nil

! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 17/Dec/2025 13:17:00'!
moduleName
	^'ctonet'! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:18:39'!
releaseClassState
	Current ifNil: [^self].
	Current isCore ifTrue: [Current := #core. ^self].
	Current isFramework ifTrue: [Current := #framework. ^self].
	('unrecognized .net version while releasing class state: ', Current printString) print.
	Current := nil.

! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 15:26:09'!
startUpCore
	"
	self startUpCore
	"
	Current := self new.
	Current InitHostingDotNETCore.
	Current Started ifFalse: [self error: 'could not start .NET core'].
	^Current! !

!CtoNET class methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:20:24'!
startUpFramework
	Current := self new.
	Current InitHostingDotNETFramework.
	Current Started ifFalse: [self error: 'could not start .NET framework'].
	^Current! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
arraySize
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	^handle uint64At: 9! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
arraySize: anObject
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	handle uint64At: 9 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
arrayType
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	^handle uint32At: 5! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
arrayType: anObject
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	handle uint32At: 5 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 28/Jan/2026 16:04:29'!
beBoolean
	self dataType: InteropBoolean! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 28/Jan/2026 16:04:16'!
beDBNull
	self dataType: InteropDBNull! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 28/Jan/2026 15:59:58'!
beEmpty
	self dataType: InteropEmpty! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 28/Jan/2026 16:04:03'!
beObject
	self dataType: InteropObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
dataType
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	^handle uint32At: 1! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
dataType: anObject
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	handle uint32At: 1 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 15:15:29'!
double
	^handle doubleAt: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:00:00'!
double: anObject
	self dataType: InteropDouble.
	handle doubleAt: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:57:43'!
handle
	^self ptr! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:57:36'!
handle: anExternalObject
	self beObject; ptr: anExternalObject getHandle! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:18'!
int32
	^handle int32At: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:25'!
int32: anObject
	handle int32At: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:57:00'!
int64
	^handle int64At: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:57:07'!
int64: anObject
	handle int64At: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
payload
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	^handle uint64At: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: ''!
payload: anObject
	"This method was automatically generated. See DotNetInterop class>>fields."
	<generated>
	handle uint64At: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:49:31'!
ptr
	^handle pointerAt: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:54:33'!
ptr: anObject
	handle pointerAt: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:13'!
uint32
	^handle uint32At: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:22'!
uint32: anObject
	handle uint32At: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:51'!
uint64
	^handle uint64At: 17! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:56:42'!
uint64: anObject
	handle uint64At: 17 put: anObject! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:54:55'!
wstr
	^handle ptr ! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 15/Dec/2025 14:54:59'!
wstr: anObject
	handle ptr: anObject! !

!DotNETInteropData class methodsFor: 'as yet unclassified' stamp: 'JEP 15/Dec/2025 12:57:03'!
fields
	"
	self defineFields
	"
	^#(
		(dataType	'uint32')
		(arrayType	'uint32')
		(arraySize	'uint64')
		(payload	'uint64')
	)! !

!CharacterSequence methodsFor: '*DotNet-Core' stamp: 'JEP 18/Dec/2025 17:23:33'!
asUtf16Bytes
	^ByteArray streamContents: [ :outStream |
		self do: [ :c |
			Character
				evaluate: [ :byte |
					outStream
						nextPut: (byte bitAnd: 16rFF);
						nextPut: (byte >> 8)]
				withUtf16WordsOf: c codePoint ].
		outStream nextPut: 0; nextPut: 0 ]! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:15:00'!
boolean: aBoolean
	self beBoolean; int32: (aBoolean ifTrue: [1] ifFalse: [0])! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:15:00'!
character: aCharacter
	self dataType: InteropChar; int32: aCharacter codePoint! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:15:00'!
integer: anInteger
	(anInteger between: -16r80000000 and: 16r7FFFFFFF) ifTrue: [^self dataType: InteropInt32; int32: anInteger].
	(anInteger between: -16r8000000000000000 and: 16r7FFFFFFFFFFFFFFF) ifTrue: [^self dataType: InteropInt64; int64: anInteger].
	self dataType: InteropUInt64; uint64: anInteger! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:15:00'!
string: aString
	"The copy lives outside the image, and has to be released with freeString."
	self dataType: InteropString; ptr: aString asUtf16Bytes copyToExternalMemory! !

!DotNETInteropData methodsFor: 'releasing' stamp: 'JEP 22/Dec/2026 13:15:00'!
freeString
	self dataType = InteropString ifTrue: [self ptr free]! !

!DotNETInteropData methodsFor: 'accessing' stamp: 'JEP 22/Dec/2026 13:15:00'!
value
	| type |
	type := self dataType.
	(type = InteropEmpty or: [type = InteropDBNull]) ifTrue: [^nil].
	type = InteropBoolean ifTrue: [^self int32 ~= 0].
	type = InteropChar ifTrue: [^Character codePoint: self int32].
	type = InteropDouble ifTrue: [^self double].
	type = InteropInt64 ifTrue: [^self int64].
	type = InteropUInt64 ifTrue: [^self uint64].
	(type = InteropUInt16 or: [type = InteropUInt32]) ifTrue: [^self uint32].
	type = InteropString ifTrue: [^self ptr utf16StringAt: 1 maxLength: nil stopAtNull: true].
	(type between: InteropSByte and: InteropInt32) ifTrue: [^self int32].
	^self ptr! !

!Boolean methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new boolean: self! !

!Character methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new character: self! !

!CharacterSequence methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new string: self! !

!Float methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new double: self! !

!Integer methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new integer: self! !

!UndefinedObject methodsFor: '*DotNet-Core' stamp: 'JEP 22/Dec/2026 13:15:00'!
asDotNETData
	^DotNETInteropData new beEmpty! !
DotNETTypeCodes initialize!
