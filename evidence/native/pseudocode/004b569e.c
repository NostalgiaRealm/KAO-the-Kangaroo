// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004b569e

/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if (DAT_00647c38 == 1) {
    FUN_004bd20d();
  }
  FUN_004bd246(param_1);
  (*(code *)PTR___exit_004e0738)(0xff);
  return;
}


