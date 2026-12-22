| report |
report := [ | result |
	Feature require: 'Tests-DotNet'.
	result := (Smalltalk classNamed: 'DotNetTest') buildSuite run.
	result printString, String newLineString, (result hasPassed ifTrue: ['PASSED'] ifFalse: ['FAILED']), String newLineString]
		on: UnhandledError, Error
		do: [:e | 'could not run: ', e messageText printString, String newLineString].
(DirectoryEntry currentDirectory // 'cuis-tests.txt') fileContents: report.
Smalltalk quitPrimitive.
