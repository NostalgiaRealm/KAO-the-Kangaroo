/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10006adc FUN_10006adc
 * Signature and identifiers may be inferred. Body: 10006adc-10006c24
 * Decompiler message: 
 */

uint __cdecl FUN_10006adc(int param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  DWORD DVar3;
  DWORD DVar4;
  
  DVar3 = GetTickCount();
  while (*(char *)(param_1 + 1) == '\0') {
    if (*(char *)(param_1 + 0x40) != '\0') goto LAB_10006bde;
    DVar4 = GetTickCount();
    if ((uint)(param_2 * 1000) < DVar4 - DVar3) {
      FUN_10003483((uint *)s__ASR10TmOt_10016134);
      FUN_1000663b();
      while( true ) {
        DVar4 = GetTickCount();
        if ((uint)((param_2 * 5 + 0xf) * 200) <= DVar4 - DVar3) {
          FUN_10003483((uint *)s__ASR10TmOt1_10016140);
          return 0xffffff00;
        }
        if (*(char *)(param_1 + 1) != '\0') break;
        if (*(char *)(param_1 + 0x40) != '\0') {
          return 0xffffff00;
        }
      }
      return 0xffffff00;
    }
  }
  if (*(char *)(param_1 + 1) == '\x01') {
    FUN_10003483((uint *)s__ASR10OK_1001614c);
    return 0;
  }
LAB_10006bde:
  uVar2 = *(ushort *)(param_1 + 0x4c);
  bVar1 = *(byte *)(param_1 + 1);
  FUN_10003483((uint *)s__ASR10SnsERR_10016158);
  return (uint)uVar2 << 0x10 | (uint)bVar1 | 0x8000;
}

