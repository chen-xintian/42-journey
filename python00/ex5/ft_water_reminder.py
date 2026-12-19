def ft_water_reminder() -> None: 
    Days_since_last_watered = int(input("Days since last watering: "))
    if Days_since_last_watered > 2: 
        print("Water the plants!")
    else:
        print("Plants are fine")
