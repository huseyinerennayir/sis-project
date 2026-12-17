# SIS Live Demonstration

## 1. Start the system

    ./scripts/start.sh

## 2. Check system resources

    ./scripts/status.sh

## 3. List existing records

    ./scripts/start.sh list

Use the following test ID only if it is unused.
Use fictional student information.

## 4. Add a student

    ./scripts/start.sh add --id 909090 \
      --name Demo --surname Student \
      --dept CSE --email demo@example.com

## 5. List students

    ./scripts/start.sh list

## 6. Update the test student

    ./scripts/start.sh update \
      --id 909090 --name Updated

## 7. Delete the test student

    ./scripts/start.sh delete --id 909090

Confirm with yes.

## 8. Verify deletion

    ./scripts/start.sh list

## 9. Review logs

    tail -n 15 logs/sis.log

## 10. Stop the system

    ./scripts/stop.sh

The database volume is preserved.
Do not reset databases containing important data.
