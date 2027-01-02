# 3. Setting up the board and Home Assistant

Do this **before wiring anything**, with only the USB cable connected to the board.

## Load the software

1. In Home Assistant, install the **ESPHome Device Builder** app and open it.
2. Add a new device, skip its set-up steps, and open its file with **Edit**.
3. Replace everything in it with [`firmware/books-counter.yaml`](../firmware/books-counter.yaml).
4. Open **Secrets** and add the five lines from [`secrets.example.yaml`](../firmware/secrets.example.yaml), with your own WiFi details, key and passwords. **Never put these on GitHub.**
   - To make the key, open Home Assistant's **Terminal & SSH** app, type `openssl rand -base64 32`, and copy the line it prints.
5. Choose **Install**, then **Manual download**, then the factory format. The first build can take a while.
6. Connect the board to your computer with the USB-C data cable. In Chrome or Edge, open [web.esphome.io](https://web.esphome.io), choose **Connect**, then **Install**, and pick the file you downloaded.
   - If the computer can't see the board, hold its **BOOT** button while you plug it in.
7. Home Assistant should discover **Books Counter**. Add it, and enter the key from step 4 if it asks.

Later updates go over WiFi, so you shouldn't need USB again.

> **Never connect USB while the 5 V charger is on.** They share one wire on this board, and joining the two supplies can damage the board or your computer. Lift the lever on the board's 5V wire first.

## The number

The clock shows the helper `input_number.books_read`. Change it by hand, or from an automation. It must be the number of books finished **this year**.

An automation called **Books Read: reset on January 1** should set it to 0 each year. To make your own:

```yaml
alias: "Books Read: reset on January 1"
triggers:
  - trigger: time
    at: "00:00:00"
  - trigger: homeassistant
    event: start
conditions:
  - >-
    {{ now().month == 1 and now().day == 1 and
       (this.attributes.last_triggered is none or
        (this.attributes.last_triggered | as_local).year < now().year) }}
actions:
  - action: input_number.set_value
    target:
      entity_id: input_number.books_read
    data:
      value: 0
```

If Home Assistant can't be reached, the last number stays up.
