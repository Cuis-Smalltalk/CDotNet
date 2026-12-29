'From Cuis7.7 [latest update: #7813] on 28 January 2026 at 4:15:22 pm'!
'Description '!
!provides: 'Tests-DotNet' 1 2!
!requires: 'DotNet' 1 8 nil!
SystemOrganization addCategory: #'Tests-DotNet'!


!classDefinition: #DotNetTest category: #'Tests-DotNet'!
TestCase subclass: #DotNetTest
	instanceVariableNames: 'ctonet'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'Tests-DotNet'!
!classDefinition: 'DotNetTest class' category: #'Tests-DotNet'!
DotNetTest class
	instanceVariableNames: ''!


!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 17:13:10'!
setUp
	CtoNET startUpCore.
	ctonet := CtoNET current! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 18/Dec/2025 10:21:42'!
test001startup
	CtoNET startUpCore.
	self assert: CtoNET current Started! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 28/Jan/2026 16:01:07'!
test010fetchType

	| type data string |
	type := ctonet TypeNamed: 'System.Reflection.Assembly' asUtf16Bytes.
	data := DotNETInteropData new handle: type.
	string := ctonet objectToString: data.
	self assert: (string includesSubString: 'System.Reflection.Assembly')! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:00:00'!
test020sendStatic

	| type arg result |
	type := ctonet TypeNamed: 'System.Math' asUtf16Bytes.
	arg := DotNETInteropData new double: 9.0.
	result := DotNETInteropData new.
	ctonet SendStatic: 'Sqrt' asUtf16Bytes type: type getHandle argCount: 1 args: arg getHandle result: result getHandle.
	self assert: 3.0 equals: result double! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:15:00'!
test030valuesAreConverted

	{nil. true. false. 42. -42. 16r7FFFFFFFFF. -16r7FFFFFFFFF. 16rFFFFFFFFFFFFFFFF. 2.5. $a. 'hello'. ''} do: [:each | | data |
		data := each asDotNETData.
		self assert: each equals: data value]! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 29/Dec/2026 14:01:00'!
test031stringsSurviveGarbageCollection

	| data |
	data := 'hello' asDotNETData.
	Smalltalk garbageCollect.
	self assert: 'hello' equals: data value! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:15:00'!
test040handleSendsMessages

	| list |
	list := (DotNETHandle typeNamed: 'System.Collections.ArrayList') construct.
	list send: 'Add' with: 42.
	list send: 'Add' with: 'hello'.
	self assert: 2 equals: (list send: 'get_Count').
	self assert: (list send: 'Contains' with: 42).
	self deny: (list send: 'Contains' with: 43).
	self assert: 'hello' equals: (list send: 'get_Item' with: 1).
	list release! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:15:00'!
test041handleSignalsErrors

	| math |
	self should: [DotNETHandle typeNamed: 'No.Such.Type'] raise: DotNETError.
	math := DotNETHandle typeNamed: 'System.Math'.
	self should: [math sendStatic: 'NoSuchMethod' withArguments: #()] raise: DotNETError.
	self assert: 3.0 equals: (math sendStatic: 'Sqrt' withArguments: #(9.0))! !

!DotNetTest methodsFor: 'as yet unclassified' stamp: 'JEP 22/Dec/2026 13:15:00'!
test050objectForwardsMessages

	| list copy |
	list := DotNETObject on: (DotNETHandle typeNamed: 'System.Collections.ArrayList') construct.
	list Add: 42; Insert: 0 value: 'first'.
	copy := list Clone.
	copy Add: list.
	self assert: 2 equals: list get_Count.
	self assert: 3 equals: copy get_Count.
	self assert: 'first' equals: (copy get_Item: 0).
	self assert: (copy Contains: list).
	self should: [list NoSuchMethod] raise: DotNETError! !
