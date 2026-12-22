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
