#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#
# Copyright (c) 2024 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import psutil
import time
import smtplib
import numpy as np
import csv
import os
import logging
from datetime import datetime
from email.mime.text import MIMEText
from email.mime.multipart import MIMEMultipart
from flask import Flask, render_template, request
from apscheduler.schedulers.background import BackgroundScheduler
import matplotlib.pyplot as plt
from io import BytesIO
import base64
import argparse

app = Flask(__name__)
logger = logging.getLogger(__name__)
logging.basicConfig(level=logging.INFO)

class SystemMonitor:
    def __init__(self, pid, memory_threshold=1000, interval=1.0, report_file='memory_usage_report.csv', max_history=60):
        self.pid = pid
        self.memory_threshold = memory_threshold
        self.interval = interval
        self.report_file = report_file
        self.max_history = max_history
        self.process = None
        self.memory_history = []
        self.cpu_history = []
        self.disk_io_history = []
        self.network_io_history = []
        self.running = False
        self.avg_memory = 0
        self.std_memory = 0
        self.avg_cpu = 0
        self.std_cpu = 0
        self.avg_disk_io = 0
        self.std_disk_io = 0
        self.avg_network_io = 0
        self.std_network_io = 0
        self.disk_usage_history = []
        self.network_usage_history = []
        self.avg_disk_usage = 0
        self.std_disk_usage = 0
        self.avg_network_usage = 0
        self.std_network_usage = 0

    def monitor_system(self):
        self.running = True
        try:
            self.process = psutil.Process(self.pid)
        except psutil.NoSuchProcess:
            logger.error(f"Process with pid {self.pid} does not exist.")
            return

        with open(self.report_file, mode='w', newline='') as file:
            writer = csv.writer(file)
            writer.writerow(['Timestamp', 'RSS (MB)', 'Virtual Memory (MB)', 'Shared Memory (MB)', 'CPU (%)', 'Disk I/O (B/s)', 'Network I/O (B/s)'])
            writer.writerow(['Timestamp', 'RSS (MB)', 'Virtual Memory (MB)', 'Shared Memory (MB)', 'CPU (%)', 'Disk I/O (B/s)', 'Network I/O (B/s)', 'Disk Usage (%)', 'Network Usage (%)'])

            while self.running:
                timestamp = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
                rss, virtual, shared = self.get_memory_info()
                cpu = self.get_cpu_info()
                disk_io = self.get_disk_io_info()
                network_io = self.get_network_io_info()
                disk_usage = self.get_disk_usage_info()
                network_usage = self.get_network_usage_info()

                writer.writerow([timestamp, rss, virtual, shared, cpu, disk_io, network_io])
                writer.writerow([timestamp, rss, virtual, shared, cpu, disk_io, network_io, disk_usage, network_usage])

                self.memory_history.append(rss)
                self.cpu_history.append(cpu)
                self.disk_io_history.append(disk_io)
                self.network_io_history.append(network_io)
                self.disk_usage_history.append(disk_usage)
                self.network_usage_history.append(network_usage)

                if len(self.memory_history) > self.max_history:
                    self.memory_history.pop(0)
                    self.cpu_history.pop(0)
                    self.disk_io_history.pop(0)
                    self.network_io_history.pop(0)
                    self.disk_usage_history.pop(0)
                    self.network_usage_history.pop(0)

                self.avg_memory = np.mean(self.memory_history)
                self.std_memory = np.std(self.memory_history)
                self.avg_cpu = np.mean(self.cpu_history)
                self.std_cpu = np.std(self.cpu_history)
                self.avg_disk_io = np.mean(self.disk_io_history)
                self.std_disk_io = np.std(self.disk_io_history)
                self.avg_network_io = np.mean(self.network_io_history)
                self.std_network_io = np.std(self.network_io_history)
                self.avg_disk_usage = np.mean(self.disk_usage_history)
                self.std_disk_usage = np.std(self.disk_usage_history)
                self.avg_network_usage = np.mean(self.network_usage_history)
                self.std_network_usage = np.std(self.network_usage_history)

                logger.info(f"Average Memory Usage: {self.avg_memory:.2f} MB, Standard Deviation: {self.std_memory:.2f} MB")
                logger.info(f"Average CPU Usage: {self.avg_cpu:.2f} %, Standard Deviation: {self.std_cpu:.2f} %")
                logger.info(f"Average Disk I/O: {self.avg_disk_io:.2f} B/s, Standard Deviation: {self.std_disk_io:.2f} B/s")
                logger.info(f"Average Network I/O: {self.avg_network_io:.2f} B/s, Standard Deviation: {self.std_network_io:.2f} B/s")
                logger.info(f"Average Disk Usage: {self.avg_disk_usage:.2f} %, Standard Deviation: {self.std_disk_usage:.2f} %")
                logger.info(f"Average Network Usage: {self.avg_network_usage:.2f} %, Standard Deviation: {self.std_network_usage:.2f} %")

                if rss > self.memory_threshold:
                    self.send_alert_email(
                        f"Warning: High Memory Usage Detected (PID: {self.pid})",
                        f"The process with PID {self.pid} is using {rss:.2f} MB of memory, which exceeds the threshold.",
                        'recipient@example.com'
                    )

                time.sleep(self.interval)

    def get_memory_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0, 0, 0

        memory_info = self.process.memory_info()
        rss = memory_info.rss / (1024 ** 2)
        virtual = memory_info.vms / (1024 ** 2)
        shared = memory_info.shared / (1024 ** 2)
        logger.info(f"RSS: {rss:.2f} MB, Virtual: {virtual:.2f} MB, Shared: {shared:.2f} MB")
        return rss, virtual, shared

    def get_cpu_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0

        cpu_percent = self.process.cpu_percent(interval=1)
        logger.info(f"CPU Usage: {cpu_percent:.2f}%")
        return cpu_percent

    def get_disk_io_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0

        disk_io = self.process.io_counters()
        disk_io_bytes = disk_io.read_bytes + disk_io.write_bytes
        logger.info(f"Disk I/O: {disk_io_bytes:.2f} B/s")
        return disk_io_bytes

    def get_network_io_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0

        network_io = self.process.io_counters()
        network_io_bytes = network_io.bytes_sent + network_io.bytes_recv
        logger.info(f"Network I/O: {network_io_bytes:.2f} B/s")
        return network_io_bytes

    def get_disk_usage_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0

        disk_usage = psutil.disk_usage('/')
        disk_usage_percent = disk_usage.percent
        logger.info(f"Disk Usage: {disk_usage_percent:.2f}%")
        return disk_usage_percent

    def get_network_usage_info(self):
        if not self.process or not self.process.is_running():
            logger.warning("Process has terminated.")
            self.stop_monitor()
            return 0

        net_io = psutil.net_io_counters()
        net_usage_percent = (net_io.bytes_sent + net_io.bytes_recv) / (1024 ** 2)
        logger.info(f"Network Usage: {net_usage_percent:.2f} MB/s")
        return net_usage_percent

    def send_alert_email(self, subject, message, recipient_email):
        msg = MIMEMultipart()
        msg['From'] = 'your_email@example.com'
        msg['To'] = recipient_email
        msg['Subject'] = subject
        msg.attach(MIMEText(message, 'plain'))

        try:
            with smtplib.SMTP('smtp.example.com') as server:
                server.starttls()
                server.login('your_email@example.com', 'your_password')
                server.sendmail('your_email@example.com', recipient_email, msg.as_string())
                logger.info(f"Alert email sent to {recipient_email}")
        except Exception as e:
            logger.error(f"Failed to send email: {str(e)}")

    def stop_monitor(self):
        self.running = False
        if self.process:
            logger.info(f"Stopping system monitoring for process {self.pid}")
            self.process.terminate()

@app.route('/graph')
def graph():
    try:
        with open('memory_usage_report.csv', 'r') as f:
            reader = csv.reader(f)
            next(reader)
            timestamps = []
            rss_values = []
            cpu_values = []
            disk_io_values = []
            network_io_values = []
            disk_usage_values = []
            network_usage_values = []

            for row in reader:
                timestamps.append(row[0])
                rss_values.append(float(row[1]))
                cpu_values.append(float(row[4]))
                disk_io_values.append(float(row[5]))
                network_io_values.append(float(row[6]))
                disk_usage_values.append(float(row[7]))
                network_usage_values.append(float(row[8]))

        fig, ax = plt.subplots(figsize=(10, 5))
        ax.plot(timestamps, rss_values, label='RSS (MB)', color='b')
        ax.set_xlabel('Timestamp')
        ax.set_ylabel('RSS (MB)')
        ax.set_title('Memory Usage Over Time')
        ax.grid(True)
        fig, axs = plt.subplots(3, 1, figsize=(10, 15))
        axs[0].plot(timestamps, rss_values, label='RSS (MB)', color='b')
        axs[0].set_xlabel('Timestamp')
        axs[0].set_ylabel('RSS (MB)')
        axs[0].set_title('Memory Usage Over Time')
        axs[0].grid(True)

        axs[1].plot(timestamps, cpu_values, label='CPU (%)', color='g')
        axs[1].set_xlabel('Timestamp')
        axs[1].set_ylabel('CPU (%)')
        axs[1].set_title('CPU Usage Over Time')
        axs[1].grid(True)

        axs[2].plot(timestamps, disk_usage_values, label='Disk Usage (%)', color='r')
        axs[2].plot(timestamps, network_usage_values, label='Network Usage (%)', color='y')
        axs[2].set_xlabel('Timestamp')
        axs[2].set_ylabel('Usage (%)')
        axs[2].set_title('Disk and Network Usage Over Time')
        axs[2].grid(True)
        axs[2].legend()

        # Convert plot to base64 string for embedding in HTML
        img_stream = BytesIO()
        plt.xticks(rotation=45)
        plt.tight_layout()
        plt.savefig(img_stream, format='png')
        img_stream.seek(0)
        img_base64 = base64.b64encode(img_stream.getvalue()).decode()

        return render_template('graph.html', img_data=img_base64)
    except Exception as e:
        logger.error(f"Error generating graph: {str(e)}")
        return "Error generating memory usage graph."

class Config:
    def __init__(self, pid, memory_threshold=1000, interval=1.0, report_file='memory_usage_report.csv', max_history=60):
        self.pid = pid
        self.memory_threshold = memory_threshold
        self.interval = interval
        self.report_file = report_file
        self.max_history = max_history

def log_memory_usage(pid, rss, virtual, shared):
    logger.info(f"Memory usage for process {pid}: RSS={rss:.2f} MB, Virtual={virtual:.2f} MB, Shared={shared:.2f} MB")

def handle_error(error):
    logger.error(f"Error: {str(error)}")

def test_memory_monitor():
    monitor = MemoryMonitor(pid=1234)
    monitor.monitor_memory()
    monitor = SystemMonitor(pid=1234)
    monitor.monitor_system()

def generate_documentation():
    print("Memory Monitor Documentation")
    print("===========================")
    print("This is a memory monitor that monitors the memory usage of a process.")
    print("It can send alert emails when the memory usage exceeds a threshold.")
    print("It can also generate a report of the memory usage over time.")
    print("Usage: python memory_monitor.py [pid] [memory_threshold] [interval] [report_file] [max_history]")


def main():
    parser = argparse.ArgumentParser(description='Monitor the memory usage of a process.')
    parser.add_argument('pid', type=int, help='The process ID to monitor.')
    parser.add_argument('--memory_threshold', type=float, default=1000, help='The memory threshold in MB.')
    parser.add_argument('--interval', type=float, default=1.0, help='The interval in seconds between memory checks.')
    parser.add_argument('--report_file', type=str, default='memory_usage_report.csv', help='The file to write the memory usage report to.')
    parser.add_argument('--max_history', type=int, default=60, help='The maximum number of memory usage values to keep in history.')
    args = parser.parse_args()

    monitor = MemoryMonitor(args.pid, args.memory_threshold, args.interval, args.report_file, args.max_history)
    monitor.monitor_memory()
    monitor = SystemMonitor(args.pid, args.memory_threshold, args.interval, args.report_file, args.max_history)
    monitor.monitor_system()

if __name__ == '__main__':
    main()

