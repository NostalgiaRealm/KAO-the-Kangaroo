// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004b5737

void FUN_004b5737(void)

{
  int iVar1;
  code *pcVar2;
  
  iVar1 = CallDLL("KERNEL32");
  if (iVar1 != 0) {
    pcVar2 = (code *)CallDLL(iVar1,"IsProcessorFeaturePresent");
    if (pcVar2 != (code *)0x0) {
      (*pcVar2)(0);
      return;
    }
  }
  FUN_004b56f9();
  return;
}


