#ifndef MAPPING_H
#define MAPPING_H
typedef union{
  uint64_t raw;
  struct __attribute__ ((packed)){
    uint64_t ppn :22;
    uint16_t asid :9;
    uint8_t mode:1;
  }satp_struct;
}satp;
#endif //MAPPING_H