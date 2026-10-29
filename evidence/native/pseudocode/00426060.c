// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00426060

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00426060(void)

{
  float fVar1;
  short sVar2;
  float10 fVar3;
  
  fVar3 = (float10)DAT_00524910 - (float10)DAT_005248c0;
  fVar1 = (float)((float10)DAT_00524918 - (float10)DAT_005248c8);
  if ((float10)_DAT_004c7280 <
      ((float10)DAT_00524914 - (float10)DAT_005248c4) *
      ((float10)DAT_00524914 - (float10)DAT_005248c4) +
      fVar3 * fVar3 + ((float10)DAT_00524918 - (float10)DAT_005248c8) * (float10)fVar1) {
    fpatan(fVar3,(float10)fVar1);
    sVar2 = __ftol();
    DAT_0052491c._0_2_ = -0x8000 - sVar2;
    return;
  }
  return;
}


