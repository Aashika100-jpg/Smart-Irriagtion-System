show databases;

create database irrigation;
use irrigation;

CREATE TABLE sensor_data (
    id INT AUTO_INCREMENT PRIMARY KEY,
    moisture INT,
    timestamp DATETIME    
);


select * from sensor_data;

Alter TABLE sensor_data ADD COLUMN temperature FLOAT;
ALTER TABLE sensor_data ADD COLUMN humidity FLOAT;show databases;