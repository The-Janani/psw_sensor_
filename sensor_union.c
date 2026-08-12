#include <stdio.h>
#include <string.h>

union SensorValue
{
    int integerValue;
    float floatValue;
};

struct Sensor
{
    int sensorID;
    char sensorName[50];

    int readingType;

    union SensorValue value;
};

/* Read sensor details */
void readSensor(struct Sensor *sensor)
{
    printf("Enter Sensor ID : ");
    scanf("%d", &sensor->sensorID);

    printf("\nEnter Sensor Name : ");
    scanf("%49s", sensor->sensorName);

    printf("\nChoose Reading Type\n");
    printf("1. Integer\n");
    printf("2. Float\n");

    printf("\nChoice : ");
    scanf("%d", &sensor->readingType);

    if (sensor->readingType == 1)
    {
        printf("\nEnter Integer Reading : ");
        scanf("%d", &sensor->value.integerValue);
    }
    else if (sensor->readingType == 2)
    {
        printf("\nEnter Float Reading : ");
        scanf("%f", &sensor->value.floatValue);
    }
    else
    {
        printf("Invalid choice\n");
        sensor->readingType = 0;
    }
}

/* Display sensor information */
void displaySensor(struct Sensor sensor)
{
    printf("\nSensor Details\n");
    printf("ID : %d\n", sensor.sensorID);
    printf("Name : %s\n", sensor.sensorName);

    if (sensor.readingType == 1)
    {
        printf("Reading : %d\n",
               sensor.value.integerValue);
    }
    else if (sensor.readingType == 2)
    {
        printf("Reading : %.2f\n",
               sensor.value.floatValue);
    }
    else
    {
        printf("Reading : Not Available\n");
    }
}

/* Update sensor value using pointer to union */
void updateSensor(union SensorValue *value,
                  int readingType)
{
    if (readingType == 1)
    {
        printf("\nEnter Updated Integer Value : ");
        scanf("%d", &value->integerValue);
    }
    else if (readingType == 2)
    {
        printf("\nEnter Updated Float Value : ");
        scanf("%f", &value->floatValue);
    }
}

/* Compare two unions using pass by value */
int compareSensor(union SensorValue value1,
                  union SensorValue value2,
                  int readingType)
{
    if (readingType == 1)
    {
        if (value1.integerValue == value2.integerValue)
        {
            return 1;
        }
    }
    else if (readingType == 2)
    {
        if (value1.floatValue == value2.floatValue)
        {
            return 1;
        }
    }

    return 0;
}

/* Reset sensor using pointer */
void resetSensor(struct Sensor *sensor)
{
    sensor->sensorID = 0;
    sensor->sensorName[0] = '\0';
    sensor->readingType = 0;

    sensor->value.integerValue = 0;
}

int main()
{
    struct Sensor sensor1;
    struct Sensor sensor2;

    /* Read first sensor */
    readSensor(&sensor1);

    /* Display first sensor */
    displaySensor(sensor1);

    /* Update reading */
    printf("\nUpdating Reading...\n");

    updateSensor(&sensor1.value,
                 sensor1.readingType);

    printf("\nUpdated Value : ");

    if (sensor1.readingType == 1)
    {
        printf("%d\n",
               sensor1.value.integerValue);
    }
    else if (sensor1.readingType == 2)
    {
        printf("%.2f\n",
               sensor1.value.floatValue);
    }

    /* Read second sensor */
    printf("\nEnter details for second sensor\n");

    readSensor(&sensor2);

    /* Compare sensors */
    if (sensor1.readingType == sensor2.readingType)
    {
        if (compareSensor(sensor1.value,
                          sensor2.value,
                          sensor1.readingType))
        {
            printf("\nSensor readings are equal.\n");
        }
        else
        {
            printf("\nSensor readings are different.\n");
        }
    }
    else
    {
        printf("\nCannot compare different reading types.\n");
    }

    /* Reset first sensor */
    printf("\nResetting Sensor 1...\n");

    resetSensor(&sensor1);

    displaySensor(sensor1);

    return 0;
}
