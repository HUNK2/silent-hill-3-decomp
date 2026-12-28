void htci_delay(void)
{
    unsigned int remaining = 0x8000;
    do {
    } while (--remaining != 0);
}


