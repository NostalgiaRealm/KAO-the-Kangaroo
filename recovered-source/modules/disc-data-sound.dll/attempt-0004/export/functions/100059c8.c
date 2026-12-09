/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100059c8 gap_routine_100059c8
 * Signature and identifiers may be inferred. Body: 10005986-10005a0b
 * Decompiler message: 
 */

uint * __fastcall gap_routine_100059c8(undefined4 param_1,uint *param_2)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  char cVar4;
  uint unaff_EBX;
  
  while( true ) {
    uVar1 = param_2[-1];
    cVar4 = (char)unaff_EBX;
    if ((char)uVar1 == cVar4) {
      return param_2 + -1;
    }
    if ((char)uVar1 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 8);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -3);
    }
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x10);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -2);
    }
    if (cVar2 == '\0') {
      return (uint *)0x0;
    }
    cVar2 = (char)(uVar1 >> 0x18);
    if (cVar2 == cVar4) {
      return (uint *)((int)param_2 + -1);
    }
    if (cVar2 == '\0') break;
    while( true ) {
      uVar1 = *param_2;
      uVar3 = uVar1 ^ 0xffffffff ^ uVar1 + 0x7efefeff;
      param_2 = param_2 + 1;
      if (((uVar1 ^ unaff_EBX ^ 0xffffffff ^ (uVar1 ^ unaff_EBX) + 0x7efefeff) & 0x81010100) != 0)
      break;
      if ((uVar3 & 0x81010100) != 0) {
        if ((uVar3 & 0x1010100) != 0) {
          return (uint *)0x0;
        }
        if ((uVar1 + 0x7efefeff & 0x80000000) == 0) {
          return (uint *)0x0;
        }
      }
    }
  }
  return (uint *)0x0;
}

